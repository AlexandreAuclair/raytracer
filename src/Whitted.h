#ifndef WHITTED_H
#define WHITTED_H

#include "./Tracer.h"

class Whitted : public Tracer {
public:
    Whitted(World* world, int maxDepth = 5) : Tracer(world), m_maxDepth(maxDepth) {}

    RGBColor traceRay(const Ray& ray) const;
    virtual RGBColor traceRay(const Ray& ray, int depth) const override;

private:
    int m_maxDepth;
};

#endif
