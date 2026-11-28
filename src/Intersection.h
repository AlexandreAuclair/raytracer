#ifndef INTERSECTION_H
#define INTERSECTION_H

#include "Point.h"
#include "Vector.h"
#include "RGBColor.h"
#include "Ray.h"

#include <memory>


class World;
class Material;

class Intersection {
public:
	Intersection(const World& world) : m_world(world), t(0), depth(0) {}

	RGBColor computeLighting() const;

	const World& m_world;

	Point hitPoint;
	Vector normal;
	RGBColor color;
	int depth;

	double t;
	double u, v;

	Ray m_ray;
	std::shared_ptr<Material> m_material;

	void operator=(const Intersection& i) {
		this->hitPoint = i.hitPoint;
		this->normal = i.normal;
		this->t = i.t;
		this->color = i.color;
		this->m_ray = i.m_ray;
		this->m_material = i.m_material;
		this->depth = i.depth;
		this->u = i.u;
		this->v = i.v;
	}
};

#endif
