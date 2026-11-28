#include "./RayCast.h"

#include <glm/glm.hpp>

RGBColor RayCast::traceRay(const Ray& ray) const {
	Intersection inter(*m_pWorld), nearest(*m_pWorld);
	double t;
	double tmin = std::numeric_limits<double>::max();
	bool hit = false;

	for (int i = 0; i < m_pWorld->m_objects.size(); ++i) {
		if (m_pWorld->m_accel->intersect(ray, t, inter) && t < tmin) {
			nearest = inter;
			tmin = t;
			hit = true;
			if (glm::dot(nearest.normal.toGlm(), ray.m_d.toGlm()) > 0) {
				nearest.normal = -nearest.normal;
			}
		}
	}

	if (hit) {
		return nearest.m_material->shade(nearest);
	}
	else {
		return m_pWorld->m_backgroundColor;
	}
}