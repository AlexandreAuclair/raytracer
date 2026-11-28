#include "Plane.h"

#include <glm/glm.hpp>
#include <cmath>

Plane::Plane(const double& s, const RGBColor& c) : m_size(s) {
    m_color = c;
}

bool Plane::intersect(const Ray& ray, double& t, Intersection& inter) const {
    // https://en.wikipedia.org/wiki/Line%E2%80%93plane_intersection
    Ray localRay = m_transform.applyInverseRay(ray);

    AABB box = this->boundingBox();
    double tmin, tmax;
    if (!box.intersect(localRay, tmin, tmax))
        return false;

    glm::dvec3 orig = localRay.m_o.toGlm();
    glm::dvec3 dir = glm::normalize(localRay.m_d.toGlm());

    // Plan local : z=0, normale locale
    glm::dvec3 localNormal(0, 0, 1);

    const double EPSILON = 0.000001;
    double denom = glm::dot(dir, localNormal);
    if (fabs(denom) < EPSILON)
        return false;

    t = -orig.z / dir.z;
    if (t < 0)
        return false;

    glm::dvec3 localHit = orig + t * dir;

    // (optionnel) Plan fini de taille 1x1
    if (fabs(localHit.x) > m_size / 2 || fabs(localHit.y) > m_size / 2)
        return false;

    if (t <= ray.m_mint || t >= ray.m_maxt) return false;
    // Repasse en espace monde
    glm::dvec3 worldHit = m_transform.applyPoint(localHit);
    glm::dvec3 worldNormal = glm::normalize(m_transform.applyNormal(localNormal));

    // Remplir l'intersection
    inter.hitPoint = Point(worldHit);
    inter.normal = Vector(worldNormal);
    inter.t = glm::length(worldHit - ray.m_o.toGlm());
    inter.color = getColor();
    inter.m_ray = ray;
    inter.m_material = m_material;
    inter.u = (localHit.x + m_size * 0.5) / m_size;
    inter.v = (localHit.y + m_size * 0.5) / m_size;
    return true;
}

AABB Plane::boundingBox() const {
    double eps = 0.001;
    return AABB(
        Point(-m_size / 2, -m_size / 2, -eps),
        Point(m_size / 2, m_size / 2,  eps)
    );
}

double Plane::area() const {
	return m_size * m_size;
}