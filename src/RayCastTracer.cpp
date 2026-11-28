#include "RayCastTracer.h"

#include "Intersection.h"

RGBColor RayCastTracer::traceRay(const Ray& a_ray) const {
    double t;
    Intersection inter(*m_pWorld);

    if (m_pWorld->m_accel->intersect(a_ray, t, inter)) {
        return inter.color;
    }

    return m_pWorld->m_backgroundColor;
}