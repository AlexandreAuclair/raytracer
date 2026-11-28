#include "Cone.h"

#include <glm/gtc/constants.hpp>

Cone::Cone(const double& h, const double& r, const RGBColor& c) : m_height(h), m_radius(r) {
	m_color = c;
}
bool Cone::intersect(const Ray& ray, double& t, Intersection& inter) const {
    Ray localRay = m_transform.applyInverseRay(ray);

    AABB box = this->boundingBox();
    double tmin, tmax;
    if (!box.intersect(localRay, tmin, tmax))
        return false; 

    glm::dvec3 o = localRay.m_o.toGlm();
    glm::dvec3 d = glm::normalize(localRay.m_d.toGlm());
    const double EPS = 1e-6;
    double k = m_radius / m_height; // pente 

    double a = d.x * d.x + d.z * d.z - (k * k) * d.y * d.y;
    double b = 2.0 * (o.x * d.x + o.z * d.z - (k * k) * (o.y - 1.0) * d.y);
    double c = o.x * o.x + o.z * o.z - (k * k) * (o.y - 1.0) * (o.y - 1.0);

    double disc = b * b - 4.0 * a * c;
    if (disc < 0.0) return false;

    double sqrtDisc = sqrt(disc);
    double t0 = (-b - sqrtDisc) / (2.0 * a);
    double t1 = (-b + sqrtDisc) / (2.0 * a); 
    if (t0 > t1) std::swap(t0, t1);

    double yHit = o.y + t0*d.y;
    if (t0 > EPS && yHit >= 0 && yHit <= m_height)
        t = t0;
    else {
        // try t1
        yHit = o.y + t1*d.y;
        if (t1 > EPS && yHit >= 0 && yHit <= m_height)
            t = t1;
        else
            return false;
    }
    
    glm::dvec3 localHit = o + t * d; 
    double theta = atan2(localHit.z, localHit.x);
    glm::dvec3 localNormal = glm::normalize(glm::dvec3(localHit.x, -(k*k) * glm::sqrt(localHit.x * localHit.x + localHit.z * localHit.z), localHit.z));
    glm::dvec3 worldHit = m_transform.applyPoint(localHit);

    double worldT = glm::length(worldHit - ray.m_o.toGlm());
    if (worldT <= ray.m_mint || worldT >= ray.m_maxt) return false;

    glm::dvec3 worldNormal = glm::normalize(m_transform.applyNormal(localNormal));
    inter.hitPoint = Point(worldHit);
    inter.normal = Vector(worldNormal);
    t = worldT;
    inter.t = worldT;
    inter.color = getColor();
    inter.m_ray = ray;
    inter.m_material = m_material;
    inter.u = (theta + glm::pi<double>()) * glm::one_over_two_pi<double>();
    inter.v = (localHit.y + m_height / 2.0) / m_height;
    return true;
}

AABB Cone::boundingBox() const {
    return AABB(
        Point(-m_radius, -m_height, -m_radius),
        Point(m_radius, m_height, m_radius)
    );
}

double Cone::area() const {
	return (glm::pi<double>() * m_radius * m_radius) + (glm::pi<double>() * m_radius * glm::sqrt((m_radius * m_radius) + (m_height * m_height)));
}