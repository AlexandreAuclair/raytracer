#include "DirectIlluminationTracer.h"
#include "Light/PointLight.h"



DirectIlluminationTracer::DirectIlluminationTracer(World* world)
    : Tracer(world)
{
}

RGBColor DirectIlluminationTracer::traceRay(const Ray& ray) const {
    double t;
    Intersection inter(*m_pWorld);

    // Intersection avec la scène (via accélérateur)
    if (m_pWorld->m_accel->intersect(ray, t, inter)) {
        return inter.computeLighting();
    }
    
    return m_pWorld->m_backgroundColor;
}