#ifndef TRACER_H
#define TRACER_H

#include "RGBColor.h"
#include "Ray.h"
#include "World.h"

class Tracer {
public:
	Tracer() {}
	Tracer(World* world = nullptr) : m_pWorld(world) {}

	virtual RGBColor traceRay(const Ray& a_ray) const = 0;

	virtual RGBColor traceRay(const Ray& ray, int depth) const {
		return traceRay(ray);
	}

protected:
	World* m_pWorld;
};

#endif
