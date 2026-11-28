#ifndef CYLINDRE_H
#define CYLINDRE_H

#include "Shape.h"

#include "../Point.h"
#include "../Normal.h"
#include "../Ray.h"
#include "../Intersection.h"
#include "../AABB.h"

class Cylindre : public Shape {
public:
    Cylindre(const double& r, const double& h, const RGBColor& c = RGBColor());

    bool intersect(const Ray& ray, double& t, Intersection& inter) const override;
    AABB boundingBox() const override;
    double area() const override;

private:
    double m_radius;
    double m_height;
};

#endif
