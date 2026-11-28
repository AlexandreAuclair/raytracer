#ifndef DISQUE_H
#define DISQUE_H

#include "Shape.h"

#include "../Point.h"
#include "../Normal.h"
#include "../Ray.h"
#include "../Intersection.h"
#include "../AABB.h"

class Disque : public Shape {
public:
    Disque(const double& r1, const double& r2, const RGBColor& c = RGBColor());

    bool intersect(const Ray& ray, double& t, Intersection& inter) const override;
    AABB boundingBox() const override;
    double area() const override;

private:
    double m_radius_ext;
    double m_radius_int;
};

#endif
