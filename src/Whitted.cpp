#include "Whitted.h"
#include <limits>
#include <glm/glm.hpp>

RGBColor Whitted::traceRay(const Ray& ray) const {
    return traceRay(ray, 0);
}

RGBColor Whitted::traceRay(const Ray& ray, int depth) const {

    if (depth > m_maxDepth) {
        return RGBColor(0.5, 0.5, 0.5);
    }

    Intersection inter(*m_pWorld), nearest(*m_pWorld);
    double t, tmin = std::numeric_limits<double>::max();
    bool hit = false;

    // Trouver l'intersection la plus proche
    for (int i = 0; i < m_pWorld->m_objects.size(); ++i) {
        if (m_pWorld->m_accel->intersect(ray, t, inter) && t < tmin) {
            nearest = inter;
            tmin = t;
            hit = true;
            if (depth > 4) {
                hit = true;
            }

            // flip normale si nécessaire
            if (glm::dot(nearest.normal.toGlm(), ray.m_d.toGlm()) > 0) {
                nearest.normal = -nearest.normal;
            }

        }
    }

    if (!hit) {
        return m_pWorld->m_backgroundColor;
    }

    // Le shade du matériau doit maintenant appeler récursivement traceRay pour la réflexion
    nearest.m_ray = ray;
    nearest.depth = depth;   // si tu veux stocker la profondeur dans Intersection

    return nearest.m_material->shade(nearest);
}
