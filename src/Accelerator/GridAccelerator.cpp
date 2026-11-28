// GridAccelerator_fixed.cpp
#include "GridAccelerator.h"

#include <cmath>
#include <algorithm>
#include <limits>

GridAccelerator::GridAccelerator(const std::vector<std::shared_ptr<Shape>>& objects)
{
    if (objects.empty()) return;

    AABB worldBB;
    for (auto& obj : objects) {
        AABB localBox = obj->boundingBox();
        AABB worldBox = transformAABB(localBox, obj->getTransform());
        worldBB = AABB::combine(worldBB, worldBox);
    }
    m_bb = worldBB;

    // diag and volume
    glm::dvec3 diag = m_bb.max.toGlm() - m_bb.min.toGlm();
    double volume = std::max(1e-12, diag.x * diag.y * diag.z);

    // average scene size
    double avgSize = (diag.x + diag.y + diag.z) / 3.0;

    // density cells par unit length
    double density = std::clamp(0.02 * avgSize, 3.0, 50.0);


    double cubeRoot = cbrt((density * static_cast<double>(objects.size())) / volume);

    // compute number of cells per axis
    for (int i = 0; i < 3; ++i) {
        double axisLen = diag[i];
        if (axisLen <= 1e-9) {
            m_nCells[i] = 1;
        }
        else {
            int n = static_cast<int>(std::max(1.0, axisLen * cubeRoot));
            m_nCells[i] = std::clamp(n, 1, 150);
        }
    }

    // compute cell widths; if axis length is zero put a small epsilon to avoid div0 later
    double eps = 1e-9;
    m_cellWidth = Vector(
        (diag.x > 0.0 ? diag.x : eps) / m_nCells[0],
        (diag.y > 0.0 ? diag.y : eps) / m_nCells[1],
        (diag.z > 0.0 ? diag.z : eps) / m_nCells[2]
    );

    m_invCellWidth = Vector(
        1.0 / m_cellWidth.x(),
        1.0 / m_cellWidth.y(),
        1.0 / m_cellWidth.z()
    );

    // Allocate cells
    m_cells.clear();
    m_cells.resize(m_nCells[0] * m_nCells[1] * m_nCells[2]);

    // Note: Important -> use the same indexing mapping everywhere:
    // index = (x * ny + y) * nz + z
    for (auto& obj : objects) {
        AABB box = obj->boundingBox();
        AABB worldBox = transformAABB(box, obj->getTransform());
        // clamp spaceToCell so indices are in [0, n-1]
        int ixmin = spaceToCell(worldBox.min, 0);
        int iymin = spaceToCell(worldBox.min, 1);
        int izmin = spaceToCell(worldBox.min, 2);
        int ixmax = spaceToCell(worldBox.max, 0);
        int iymax = spaceToCell(worldBox.max, 1);
        int izmax = spaceToCell(worldBox.max, 2);

        for (int i = ixmin; i <= ixmax; ++i)
            for (int j = iymin; j <= iymax; ++j)
                for (int k = izmin; k <= izmax; ++k) {
                    int index = (i * m_nCells[1] + j) * m_nCells[2] + k;
                    m_cells[index].addObject(obj);
                }
    }
}

AABB GridAccelerator::objectBound() const { return m_bb; }
AABB GridAccelerator::worldBound() const { return m_bb; }

bool GridAccelerator::intersect(const Ray& ray, double& t, Intersection& inter) const
{
    double tEnter, tExit;
    if (!m_bb.intersect(ray, tEnter, tExit))
        return false;

    if (tExit < 0.0) return false;
    if (tEnter < 0.0) tEnter = 0.0;

    glm::dvec3 origin = ray.m_o.toGlm();
    glm::dvec3 dir = ray.m_d.toGlm();

    // starting point inside grid in world space
    glm::dvec3 pStart = origin + tEnter * dir;

    // starting cell indices
    Point pStartPt(pStart);
    int ix = spaceToCell(pStartPt, 0);
    int iy = spaceToCell(pStartPt, 1);
    int iz = spaceToCell(pStartPt, 2);

    // determine step based on direction sign
    int stepX = (dir.x > 0.0) ? 1 : ((dir.x < 0.0) ? -1 : 0);
    int stepY = (dir.y > 0.0) ? 1 : ((dir.y < 0.0) ? -1 : 0);
    int stepZ = (dir.z > 0.0) ? 1 : ((dir.z < 0.0) ? -1 : 0);

    // consistent cell index mapping (same as constructor)
    auto cellIndex = [&](int x, int y, int z) {
        return (x * m_nCells[1] + y) * m_nCells[2] + z;
        };

    // compute initial nextT for each axis (global t along ray)
    constexpr auto inf = std::numeric_limits<double>::infinity();
    double nextTx = inf, nextTy = inf, nextTz = inf;

    if (dir.x != 0.0 && stepX != 0) {
        double faceX = faceCoordinate(ix, stepX, 0);
        double rel = (faceX - pStart.x) / dir.x;
        nextTx = tEnter + rel;
    }

    if (dir.y != 0.0 && stepY != 0) {
        double faceY = faceCoordinate(iy, stepY, 1);
        double rel = (faceY - pStart.y) / dir.y;
        nextTy = tEnter + rel;
    }

    if (dir.z != 0.0 && stepZ != 0) {
        double faceZ = faceCoordinate(iz, stepZ, 2);
        double rel = (faceZ - pStart.z) / dir.z;
        nextTz = tEnter + rel;
    }

    // deltas when moving one cell along axis (always positive)
    double deltaTx = (dir.x == 0.0) ? inf : std::abs(m_cellWidth.x() / dir.x);
    double deltaTy = (dir.y == 0.0) ? inf : std::abs(m_cellWidth.y() / dir.y);
    double deltaTz = (dir.z == 0.0) ? inf : std::abs(m_cellWidth.z() / dir.z);

    bool hit = false;
    double tClosest = std::numeric_limits<double>::infinity();
    Intersection bestInter(inter);

    // safety: if starting cell indices are outside (rare), bail
    if (ix < 0 || iy < 0 || iz < 0 || ix >= m_nCells[0] || iy >= m_nCells[1] || iz >= m_nCells[2]) {
        // it's possible the ray intersects the bounding box at exactly its max; clamp once
        ix = std::clamp(ix, 0, m_nCells[0] - 1);
        iy = std::clamp(iy, 0, m_nCells[1] - 1);
        iz = std::clamp(iz, 0, m_nCells[2] - 1);
    }

    int steps = 0;
    while (ix >= 0 && iy >= 0 && iz >= 0 &&
        ix < m_nCells[0] && iy < m_nCells[1] && iz < m_nCells[2]) {

        int idx = cellIndex(ix, iy, iz);
        const Cell& cell = m_cells[idx];

        double tLocal;
        Intersection interLocal(inter);
        if (cell.intersect(ray, tLocal, interLocal)) {
            if (tLocal < tClosest) {
                tClosest = tLocal;
                hit = true;
                bestInter = interLocal;
            }
        }

        double nextBoundaryT = std::min({ nextTx, nextTy, nextTz });
        if (hit && tClosest <= nextBoundaryT) {
            t = tClosest;
            inter = bestInter;
            return true;
        }

        // advance along axis of smallest nextT
        if (nextTx < nextTy) {
            if (nextTx < nextTz) {
                // advance x
                if (stepX == 0) break;
                ix += stepX;
                nextTx += deltaTx;
            }
            else {
                // advance z
                if (stepZ == 0) break;
                iz += stepZ;
                nextTz += deltaTz;
            }
        }
        else {
            if (nextTy < nextTz) {
                // advance y
                if (stepY == 0) break;
                iy += stepY;
                nextTy += deltaTy;
            }
            else {
                // advance z
                if (stepZ == 0) break;
                iz += stepZ;
                nextTz += deltaTz;
            }
        }

        // stop if we've passed the grid exit time
        if (std::min({ nextTx, nextTy, nextTz }) > tExit) break;

        if (++steps > (m_nCells[0] * m_nCells[1] * m_nCells[2] + 10000)) break;
    }

    if (hit) {
        t = tClosest;
        inter = bestInter;
        return true;
    }
    return false;
}

int GridAccelerator::spaceToCell(const Point& p, int axis) const
{
    double relative = (p[axis] - m_bb.min[axis]) * m_invCellWidth[axis];
    int v = static_cast<int>(relative);
    return std::max(0, std::min(v, m_nCells[axis] - 1));
}

double GridAccelerator::cellToSpace(int a_p, int a_axis) const
{
    // returns world coord of cell index a_p (i.e. min + a_p * width)
    return m_bb.min[a_axis] + a_p * m_cellWidth[a_axis];
}

AABB GridAccelerator::transformAABB(const AABB& localBox, const Transform& tr)
{
    // Transforme les 8 coins et construit une nouvelle AABB englobante
    Point corners[8] = {
        { localBox.min.x(), localBox.min.y(), localBox.min.z() },
        { localBox.max.x(), localBox.min.y(), localBox.min.z() },
        { localBox.min.x(), localBox.max.y(), localBox.min.z() },
        { localBox.min.x(), localBox.min.y(), localBox.max.z() },
        { localBox.max.x(), localBox.max.y(), localBox.min.z() },
        { localBox.max.x(), localBox.min.y(), localBox.max.z() },
        { localBox.min.x(), localBox.max.y(), localBox.max.z() },
        { localBox.max.x(), localBox.max.y(), localBox.max.z() }
    };

    AABB worldBox;
    for (int i = 0; i < 8; ++i) {
        Point worldP = tr.applyPoint(corners[i].toGlm());
        worldBox = AABB::combine(worldBox, AABB(worldP, worldP));
    }
    return worldBox;
}

double GridAccelerator::faceCoordinate(int cell, int step, int axis) const
{
    // Choose the face depending on direction
    int faceCellIndex = cell + (step > 0 ? 1 : 0);

    // clamp the face index so we never read outside the grid
    faceCellIndex = std::max(0, std::min(faceCellIndex, m_nCells[axis]));

    // convert (cell index -> world coordinate)
    return cellToSpace(faceCellIndex, axis);
}
