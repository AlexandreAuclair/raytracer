#include "Sphere.h"

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

Sphere::Sphere(const double& r, const RGBColor& c) : m_radius(r) {
    m_color = c;
}

bool Sphere::intersect(const Ray& ray, double& t, Intersection& inter) const {
    Ray localRay = m_transform.applyInverseRay(ray);

    AABB box = this->boundingBox();
    double tmin, tmax;
    if (!box.intersect(localRay, tmin, tmax))
        return false; // le rayon ne touche même pas la boîte

    glm::dvec3 oc = localRay.m_o.toGlm();
    glm::dvec3 d = localRay.m_d.normalize().toGlm();

    double a = glm::dot(d, d);
    double b = 2.0 * glm::dot(oc, d);
    double c = glm::dot(oc, oc) - m_radius * m_radius;

    double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) return false;

    double sqrtDisc = std::sqrt(discriminant);
    double t0 = (-b - sqrtDisc) / (2.0 * a);
    double t1 = (-b + sqrtDisc) / (2.0 * a);

    double tHit = t0;
    if (tHit < ray.m_mint) {
        tHit = t1;
        if (tHit < ray.m_mint) return false;
    }
    if (tHit > ray.m_maxt) return false;

    t = tHit;

    if (t <= ray.m_mint || t >= ray.m_maxt) return false;

    glm::dvec3 localHit = localRay.m_o.toGlm() + t * d;
    // calcul uv
    glm::dvec3 p = glm::normalize(localHit); // normaliser pour projeter sur sphère unité

    double x = p.x;
    double y = p.y;
    double z = p.z;

    // Longitude (phi)
    double phi = atan2(z, x);
    if (phi < 0.0)
        phi += 2.0 * glm::pi<double>();

    // Latitude (theta)
    double theta = acos(y);

    // repasser en espace monde
    glm::dvec3 worldHit = m_transform.applyPoint(localHit);
    glm::dvec3 worldNormal = glm::normalize(m_transform.applyNormal(localHit));

    
    
    inter.hitPoint = Point(worldHit);
    inter.normal = Vector(worldNormal);
    inter.t = glm::length(worldHit - ray.m_o.toGlm());
    inter.color = getColor();
    inter.m_ray = ray;
    inter.m_material = m_material;
    inter.u = phi / (2.0 * glm::pi<double>());
    inter.v = theta / glm::pi<double>();
    return true;
}

AABB Sphere::boundingBox() const {
    return AABB(
        Point(-m_radius, -m_radius, -m_radius),
        Point(m_radius, m_radius, m_radius)
    );
}


double Sphere::area() const {
    return 4 * glm::pi<double>() * m_radius * m_radius;
}