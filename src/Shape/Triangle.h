#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "Shape.h"

#include "../Point.h"
#include "../Normal.h"
#include "../Ray.h"
#include "../Intersection.h"
#include "../AABB.h"

class Triangle : public Shape {
public:
    Triangle(const Point& p1, const Point& p2,const Point& p3);

    bool intersect(const Ray& ray, double& t, Intersection& inter) const override;
    AABB boundingBox() const override;
    double area() const override;

private:
    Point m_v0,m_v1,m_v2;
};

#endif