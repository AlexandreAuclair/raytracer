#include "Cube.h"

Cube::Cube(const double& s, const RGBColor& color) : m_size(s) {
    m_color = color;
}

bool Cube::intersect(const Ray& ray, double& t, Intersection& inter) const {
    // https://en.wikipedia.org/wiki/Slab_method
    // Appliquer la transformation inverse au rayon
    Ray localRay = m_transform.applyInverseRay(ray);

    AABB box = this->boundingBox();
    double tmin, tmax;
    if (!box.intersect(localRay, tmin, tmax))
        return false;

    // Cube unité [-0.5,0.5]^3 * size
    glm::dvec3 minPt(-m_size / 2.0);
    glm::dvec3 maxPt(m_size / 2.0);

    // Slab test (comme avant mais en local)
    tmin = (minPt.x - localRay.m_o.x()) / localRay.m_d.x();
    tmax = (maxPt.x - localRay.m_o.x()) / localRay.m_d.x();
    if (tmin > tmax) std::swap(tmin, tmax);

    double tymin = (minPt.y - localRay.m_o.y()) / localRay.m_d.y();
    double tymax = (maxPt.y - localRay.m_o.y()) / localRay.m_d.y();
    if (tymin > tymax) std::swap(tymin, tymax);

    if ((tmin > tymax) || (tymin > tmax)) return false;
    if (tymin > tmin) tmin = tymin;
    if (tymax < tmax) tmax = tymax;

    double tzmin = (minPt.z - localRay.m_o.z()) / localRay.m_d.z();
    double tzmax = (maxPt.z - localRay.m_o.z()) / localRay.m_d.z();
    if (tzmin > tzmax) std::swap(tzmin, tzmax);

    if ((tmin > tzmax) || (tzmin > tmax)) return false;
    if (tzmin > tmin) tmin = tzmin;
    if (tzmax < tmax) tmax = tzmax;

    if (tmax < 0) return false;

    t = (tmin >= 0) ? tmin : tmax;
    if (t < 0) return false;

    

    glm::dvec3 localHit = localRay.m_o.toGlm() + t * localRay.m_d.toGlm();

    // Repasser en espace global
    glm::dvec3 worldHit = m_transform.applyPoint(localHit);
    glm::dvec3 worldNormal = m_transform.applyNormal(faceNormal(localHit));

    double worldT = glm::length(worldHit - ray.m_o.toGlm());
    if (worldT <= ray.m_mint || worldT >= ray.m_maxt) return false;

    inter.hitPoint = Point(worldHit);
    inter.normal = Vector(glm::normalize(worldNormal));
    t = worldT;
    inter.t = worldT;
    inter.color = getColor();
    inter.m_ray = ray;
    inter.m_material = m_material;
    computeUV(localHit, inter);
    return true;
}

AABB Cube::boundingBox() const {
    double half = m_size / 2.0;
    return AABB(
        Point(-half, -half, -half),
        Point(half, half, half)
    );
}

double Cube::area() const {
	return  6 * m_size * m_size;
}

glm::dvec3 Cube::faceNormal(const glm::dvec3& localHit) const {
    // Déterminer quelle face est touchée (comme avant mais en local)
    double eps = 1e-6;
    if (fabs(localHit.x - (-m_size / 2.0)) < eps) return glm::dvec3(-1, 0, 0);
    if (fabs(localHit.x - (m_size / 2.0)) < eps) return glm::dvec3(1, 0, 0);
    if (fabs(localHit.y - (-m_size / 2.0)) < eps) return glm::dvec3(0, -1, 0);
    if (fabs(localHit.y - (m_size / 2.0)) < eps) return glm::dvec3(0, 1, 0);
    if (fabs(localHit.z - (-m_size / 2.0)) < eps) return glm::dvec3(0, 0, -1);
    return glm::dvec3(0, 0, 1);
}

void Cube::computeUV(const glm::dvec3& localHit, Intersection& inter) const
{
    const double a = m_size * 0.5;
    const double eps = 1e-4;

    double u = 0.0, v = 0.0;
    int tileX = 0, tileY = 0;

    double x = localHit.x;
    double y = localHit.y;
    double z = localHit.z;

    // +X
    if (fabs(x - a) < eps) {
        u = (z + a) / (2 * a);
        v = (y + a) / (2 * a);
        tileX = 2; tileY = 1;
    }
    // -X
    else if (fabs(x + a) < eps) {
        u = (z + a) / (2 * a);
        v = (y + a) / (2 * a);
        tileX = 0; tileY = 1;
    }
    // +Y
    else if (fabs(y - a) < eps) {
        u = (x + a) / (2 * a);
        v = (z + a) / (2 * a);
        tileX = 1; tileY = 0;
    }
    // -Y
    else if (fabs(y + a) < eps) {
        u = (x + a) / (2 * a);
        v = (z + a) / (2 * a);
        tileX = 1; tileY = 2;
    }
    // +Z
    else if (fabs(z - a) < eps) {
        u = (x + a) / (2 * a);
        v = (y + a) / (2 * a);
        tileX = 1; tileY = 1;
    }
    // -Z
    else {
        u = 1.0 - (x + a) / (2 * a); // flipped for correct orientation
        v = (y + a) / (2 * a);
        tileX = 3; tileY = 1;
    }

    inter.u = (u + tileX) * 0.25;
    inter.v = (v + tileY) * (1.0 / 3.0);
}