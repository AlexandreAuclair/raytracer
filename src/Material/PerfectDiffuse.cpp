#include "./PerfectDiffuse.h"

#include <glm/gtc/constants.hpp>

PerfectDiffuse::PerfectDiffuse()
	: m_k(0.0), m_c(0.0, 0.0, 0.0) {}

RGBColor PerfectDiffuse::f(const Intersection& inter, const Vector& wi, const Vector& wo) const {
	return m_k * m_c * glm::one_over_pi<double>();
}