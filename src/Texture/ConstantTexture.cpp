#include "ConstantTexture.h"

ConstantTexture::ConstantTexture() : m_color(0.0, 0.0, 0.0) {}

void ConstantTexture::setColor(const RGBColor& a_color) {
    m_color = a_color;
}

RGBColor ConstantTexture::getColor(const Intersection& a_inter) const {
    return m_color;
}