#include "./TextureDiffuse.h"

#include <glm/gtc/constants.hpp>

TextureDiffuse::TextureDiffuse()
	: m_k(0.0) {
}

RGBColor TextureDiffuse::f(const Intersection& inter, const Vector& wi, const Vector& wo) const {
	RGBColor c = (m_texture) ? m_texture->getColor(inter) : RGBColor(0, 0, 0);
	return m_k * c * glm::one_over_pi<double>();
}