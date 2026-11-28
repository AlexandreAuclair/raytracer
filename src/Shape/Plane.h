#ifndef PLANE_H
#define PLANE_H

#include "Shape.h"

#include "../Point.h"
#include "../Normal.h"
#include "../Ray.h"
#include "../Intersection.h"
#include "../AABB.h"

class Plane : public Shape {
public:
    Plane(const double& s, const RGBColor& c = RGBColor());

    bool intersect(const Ray& ray, double& t, Intersection& inter) const override;
    AABB boundingBox() const override;
    double area() const override;

private:
    double m_size;
};

#endif