#include "Cylindre.h"

#include <glm/gtc/constants.hpp>

Cylindre::Cylindre(const double& r, const double& h, const RGBColor& c) : m_radius(r), m_height(h) {
    m_color = c;
}

bool Cylindre::intersect(const Ray& ray, double& t, Intersection& inter) const {

    Ray localRay = m_transform.applyInverseRay(ray);

    AABB box = boundingBox();
    double tmin, tmax;
    if (!box.intersect(localRay, tmin, tmax))
        return false;

    glm::dvec3 o = localRay.m_o.toGlm();
    glm::dvec3 d = glm::normalize(localRay.m_d.toGlm());
    const double EPS = 1e-6;

    double a = d.x * d.x + d.z * d.z;
    if (fabs(a) < EPS) return false;

    double b = 2.0 * (o.x * d.x + o.z * d.z);
    double c = o.x * o.x + o.z * o.z - m_radius * m_radius;

    double disc = b * b - 4 * a * c;
    if (disc < 0.0) return false;

    double sqrtDisc = sqrt(disc);
    double t0 = (-b - sqrtDisc) / (2 * a);
    double t1 = (-b + sqrtDisc) / (2 * a);
    if (t0 > t1) std::swap(t0, t1);

    double halfH = m_height * 0.5;

    double yHit = o.y + t0 * d.y;
    if (yHit < -halfH || yHit > halfH) {
        yHit = o.y + t1 * d.y;
        if (yHit < -halfH || yHit > halfH)
            return false;
        t = t1;
    }
    else {
        t = t0;
    }

    if (t < EPS) return false;

    glm::dvec3 localHit = o + t * d;
    double theta = atan2(localHit.z, localHit.x);
    glm::dvec3 localNormal = glm::normalize(glm::dvec3(localHit.x, 0, localHit.z));

    glm::dvec3 worldHit = m_transform.applyPoint(localHit);
    glm::dvec3 worldNormal = glm::normalize(m_transform.applyNormal(localNormal));

    double worldT = glm::length(worldHit - ray.m_o.toGlm());
    if (worldT <= ray.m_mint || worldT >= ray.m_maxt) return false;

    inter.hitPoint = Point(worldHit);
    inter.normal = Vector(worldNormal);
    t = worldT;
    inter.t = t;                 // VERY IMPORTANT
    inter.color = getColor();
    inter.m_ray = ray;
    inter.m_material = m_material;
    inter.u = (theta + glm::pi<double>()) * glm::one_over_two_pi<double>();
    inter.v = (localHit.y + m_height) * glm::one_over_two_pi<double>();
    return true;
}

AABB Cylindre::boundingBox() const {
    
    return AABB(
        Point(-m_radius, -m_height*0.5, -m_radius),
        Point(m_radius, m_height*0.5, m_radius)
    );
}

double Cylindre::area() const {
	return (2 * glm::pi<double>() * m_radius * m_height) + (2 * glm::pi<double>() * m_radius * m_radius);
}