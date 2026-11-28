#ifndef AABB_H
#define AABB_H

#include "Point.h"
#include "Ray.h"

class AABB {
public:
    Point min, max;

    AABB() : min(Point(DBL_MAX, DBL_MAX, DBL_MAX)),
        max(Point(-DBL_MAX, -DBL_MAX, -DBL_MAX)) {
    }
    AABB(const Point& min, const Point& max) : min(min), max(max) {}

    bool overlaps(const AABB& other) const;
    bool contains(const Point& p) const;
    bool intersect(const Ray& ray, double& tmin, double& tmax) const;
    static AABB combine(const AABB& a, const AABB& b);
};

#endif
