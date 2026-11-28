#ifndef RAYCAST_H
#define RAYCAST_H

#include "Tracer.h"
#include "World.h"

class RayCast : public Tracer {
public:
	RayCast(World* world) : Tracer(world) {}

	RGBColor traceRay(const Ray& ray) const;
};

#endif
