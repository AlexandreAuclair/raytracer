#ifndef SPHERE_H
#define SPHERE_H

#include "Shape.h"

#include "../Intersection.h"
#include "../Point.h"
#include "../Vector.h"
#include "../Ray.h"
#include "../AABB.h"

class Sphere : public Shape {
public:
	Sphere(const double& r = 50, const RGBColor& c = RGBColor());

	bool intersect(const Ray& ray, double& t, Intersection& inter) const override;
	AABB boundingBox() const override;
	double area() const override;

private:
	double m_radius;
};

#endif