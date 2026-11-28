#include "AABB.h"
#include <algorithm>
#include <cfloat>
#include <glm/glm.hpp>

bool AABB::overlaps(const AABB& other) const {
    return (min.x() <= other.max.x() && max.x() >= other.min.x()) &&
        (min.y() <= other.max.y() && max.y() >= other.min.y()) &&
        (min.z() <= other.max.z() && max.z() >= other.min.z());
}

bool AABB::contains(const Point& p) const {
    return (p.x() >= min.x() && p.x() <= max.x() &&
        p.y() >= min.y() && p.y() <= max.y() &&
        p.z() >= min.z() && p.z() <= max.z());
}

bool AABB::intersect(const Ray& ray, double& tmin, double& tmax) const {
    // Ray-box intersection via "slab" method
    glm::dvec3 invDir = 1.0 / ray.m_d.toGlm();
    glm::dvec3 orig = ray.m_o.toGlm();

    double tx1 = (min.x() - orig.x) * invDir.x;
    double tx2 = (max.x() - orig.x) * invDir.x;
    tmin = std::min(tx1, tx2);
    tmax = std::max(tx1, tx2);

    double ty1 = (min.y() - orig.y) * invDir.y;
    double ty2 = (max.y() - orig.y) * invDir.y;
    tmin = std::max(tmin, std::min(ty1, ty2));
    tmax = std::min(tmax, std::max(ty1, ty2));

    double tz1 = (min.z() - orig.z) * invDir.z;
    double tz2 = (max.z() - orig.z) * invDir.z;
    tmin = std::max(tmin, std::min(tz1, tz2));
    tmax = std::min(tmax, std::max(tz1, tz2));

    return tmax >= tmin && tmax > 0;
}

AABB AABB::combine(const AABB& a, const AABB& b) {
    Point newMin(
        std::min(a.min.x(), b.min.x()),
        std::min(a.min.y(), b.min.y()),
        std::min(a.min.z(), b.min.z())
    );
    Point newMax(
        std::max(a.max.x(), b.max.x()),
        std::max(a.max.y(), b.max.y()),
        std::max(a.max.z(), b.max.z())
    );
    return AABB(newMin, newMax);
}