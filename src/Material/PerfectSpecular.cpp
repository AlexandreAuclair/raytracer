#include "PerfectSpecular.h"
#include "../Intersection.h"

#include <glm/glm.hpp>

PerfectSpecular::PerfectSpecular() : m_k(0.0), m_c(1.0, 1.0, 1.0) {}

RGBColor PerfectSpecular::fSample(const Intersection& inter, Vector& wi, const Vector& wo) const {
    // r = wo_reflected = -wo + 2 (n·wo) n
    double ndotwo = glm::dot(inter.normal.toGlm(), wo.toGlm());

    // r = wo - 2(n·wo)*n
    wi = (wo - inter.normal * (2.0 * ndotwo)).normalize();

    return m_k * m_c;
}

void PerfectSpecular::setCoeff(double a_k) {
    m_k = a_k;
}

void PerfectSpecular::setColor(const RGBColor& a_c) {
    m_c = a_c;
}