#ifndef DIRECT_ILLUMINATION_TRACER_H
#define DIRECT_ILLUMINATION_TRACER_H

#include "Tracer.h"
#include "World.h"
#include "Ray.h"
#include "Intersection.h"
#include "Light/PointLight.h"

class DirectIlluminationTracer : public Tracer {
public:
    DirectIlluminationTracer(World* world);
    virtual ~DirectIlluminationTracer() = default;

    virtual RGBColor traceRay(const Ray& ray) const override;
};


#endif
