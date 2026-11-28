#ifndef CONE_H
#define CONE_H

#include "Shape.h"

#include "../Point.h"
#include "../Normal.h"
#include "../Ray.h"
#include "../Intersection.h"
#include "../AABB.h"

class Cone : public Shape {
public:
    Cone(const double& h, const double& r, const RGBColor& c);

    bool intersect(const Ray& ray, double& t, Intersection& inter) const override;
    AABB boundingBox() const override;
    double area() const override;

private:
    double m_height;
    double m_radius;
};

#endif
