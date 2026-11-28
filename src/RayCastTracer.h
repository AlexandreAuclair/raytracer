#ifndef RAYCASTTRACER_H
#define RAYCASTTRACER_H

#include "Ray.h"
#include "RGBColor.h"
#include "Tracer.h"
#include "World.h"

class RayCastTracer : public Tracer {
public:
	RayCastTracer(World* world) : Tracer(world) {}

	RGBColor traceRay(const Ray& a_ray) const override;
};
#endif