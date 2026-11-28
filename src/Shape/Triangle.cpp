#include "Triangle.h"

#include <glm/glm.hpp>

Triangle::Triangle(const Point& p1, const Point& p2, const Point& p3) : m_v0(p1), m_v1(p2), m_v2(p3) {}

bool Triangle::intersect(const Ray& ray, double& t, Intersection& inter) const {
    //https://en.wikipedia.org/wiki/M%C3%B6ller%E2%80%93Trumbore_intersection_algorithm
    Ray localRay = m_transform.applyInverseRay(ray);

    AABB box = this->boundingBox();
    double tmin, tmax;
    if (!box.intersect(localRay, tmin, tmax))
        return false;
    
    // O + tD = V0 + uE1 + vE2
    // [-D E1 E2][t u v] = O - V0
    // M = [ -Dx E1x E2x ]
    //     [ -Dy E1y E2y ]
    //     [ -Dz E1z E2z ]
    // B = O - V0
    // t = det(Mt)/det(M) , u = det(Mu)/det(M) , v = det(Mv)/det(M)
    // Mt = 1er colonne remplacee par B
    // Mu = 2er colonne remplacee par B
    // Mv = 3er colonne remplacee par B

    // O = origine du rayon
    glm::dvec3 orig = localRay.m_o.toGlm();
    // D = direction du rayon
    glm::dvec3 dir = glm::normalize(localRay.m_d.toGlm());

    const double EPSILON = 0.00000001;
    // E1 = V1-V0
    glm::dvec3 edge1 = (m_v1 - m_v0).toGlm();
    // E2 = V2-V0
    glm::dvec3 edge2 = (m_v2 - m_v0).toGlm();
    // det([A,B,C]) = A * (B x C) -> det([-D,E1,E2]) => a = E1 * (D x E2)
    // h = (B x C)
    glm::dvec3 h = glm::cross(dir, edge2);
    // a = A * h
    double a = glm::dot(edge1, h);

    if (fabs(a) < EPSILON) return false;

    // 1/det(M)
    double f = 1.0 / a;
    glm::dvec3 s = orig - m_v0.toGlm();
    double s_dot_h = f * glm::dot(s, h);
    if (s_dot_h < 0.0 || s_dot_h > 1.0) return false;

    glm::dvec3 q = glm::cross(s, edge1);
    double fmul_dir_dot_q = f * glm::dot(dir, q);
    if (fmul_dir_dot_q < 0.0 || s_dot_h + fmul_dir_dot_q > 1.0) return false;

    t = f * glm::dot(edge2, q);
    if (t < EPSILON) return false;

    if (t <= ray.m_mint || t >= ray.m_maxt) return false;

    // Calculer le point d’intersection et la normale locale
    glm::dvec3 localHit = orig + t * dir;
    glm::dvec3 localNormal = glm::normalize(glm::cross(edge1, edge2));
    

    // calcul UV
    glm::dvec3 v0v1 = m_v1.toGlm() - m_v0.toGlm();
    glm::dvec3 v0v2 = m_v2.toGlm() - m_v0.toGlm();
    glm::dvec3 v0p = localHit - m_v0.toGlm();

    double d00 = glm::dot(v0v1, v0v1);
    double d01 = glm::dot(v0v1, v0v2);
    double d11 = glm::dot(v0v2, v0v2);
    double d20 = glm::dot(v0p, v0v1);
    double d21 = glm::dot(v0p, v0v2);

    double denom = d00 * d11 - d01 * d01;
    double v = (d11 * d20 - d01 * d21) / denom;
    double w = (d00 * d21 - d01 * d20) / denom;

    // Transformer en espace monde
    glm::dvec3 worldHit = m_transform.applyPoint(localHit);
    glm::dvec3 worldNormal = glm::normalize(m_transform.applyNormal(localNormal));

    inter.hitPoint = Point(worldHit);
    inter.normal = Vector(worldNormal);
    inter.t = glm::length(worldHit - ray.m_o.toGlm());
    inter.m_ray = ray;
    inter.color = getColor();
    inter.m_material = m_material;
    inter.u = w;
    inter.v = v;
    return true;
}

AABB Triangle::boundingBox() const {
    double eps = 0.001;
    Point minPt(
        std::min({ m_v0.x(), m_v1.x(), m_v2.x() }) - eps,
        std::min({ m_v0.y(), m_v1.y(), m_v2.y() }) - eps,
        std::min({ m_v0.z(), m_v1.z(), m_v2.z() }) - eps
    );
    Point maxPt(
        std::max({ m_v0.x(), m_v1.x(), m_v2.x() }) + eps,
        std::max({ m_v0.y(), m_v1.y(), m_v2.y() }) + eps,
        std::max({ m_v0.z(), m_v1.z(), m_v2.z() }) + eps
    );
    return AABB(minPt, maxPt);
}

double Triangle::area() const {
	return 0.5 * glm::length(glm::cross((m_v1 - m_v0).toGlm(), (m_v2 - m_v0).toGlm()));
}
