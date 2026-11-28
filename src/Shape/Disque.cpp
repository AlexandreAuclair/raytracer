#include "Disque.h"

#include <glm/gtc/constants.hpp>

Disque::Disque(const double& r1, const double& r2, const RGBColor& c) : m_radius_ext(r1), m_radius_int(r2) {
    m_color = c;
}

bool Disque::intersect(const Ray& ray, double& t, Intersection& inter) const {
    // Transformation du rayon dans l'espace local
    Ray localRay = m_transform.applyInverseRay(ray);

    // Test rapide avec la boîte englobante locale
    AABB box = this->boundingBox();
    double tmin, tmax;
    if (!box.intersect(localRay, tmin, tmax))
        return false;

    glm::dvec3 orig = localRay.m_o.toGlm();
    glm::dvec3 dir = glm::normalize(localRay.m_d.toGlm());
    glm::dvec3 localNormal(0, 0, 1);

    const double EPSILON = 1e-6;
    double denom = glm::dot(dir, localNormal);
    if (fabs(denom) < EPSILON) return false; // parallèle au disque

    // Calcul de t pour le plan z=0
    t = -orig.z / dir.z;
    if (t < 0) return false;

    glm::dvec3 localHit = orig + t * dir;

    // Distance du point d'intersection au centre
    double r = glm::length(glm::dvec2(localHit.x, localHit.y));

    // Test si le point est à l'intérieur de l'anneau
    if (r < m_radius_int || r > m_radius_ext)
        return false;

    if (t <= ray.m_mint || t >= ray.m_maxt) return false;
    // Repasser en espace monde
    glm::dvec3 worldHit = m_transform.applyPoint(localHit);
    glm::dvec3 worldNormal = glm::normalize(m_transform.applyNormal(localNormal));

    inter.hitPoint = Point(worldHit);
    inter.normal = Vector(worldNormal);
    inter.t = glm::length(worldHit - ray.m_o.toGlm());
    inter.color = getColor();
    inter.m_ray = ray;
    inter.m_material = m_material;
    inter.u = (localHit.x / m_radius_ext + 1.0) * 0.5;
    inter.v = (localHit.z / m_radius_ext + 1.0) * 0.5;
    return true;
}

AABB Disque::boundingBox() const {
    double eps = 0.001;
    return AABB(
        Point(-m_radius_ext, -m_radius_ext, -eps),
        Point(m_radius_ext, m_radius_ext, eps)
    );
}

double Disque::area() const {
	return glm::pi<double>() * (m_radius_ext * m_radius_ext -  m_radius_int * m_radius_int);
}