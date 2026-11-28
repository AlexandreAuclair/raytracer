#include "Normal.h"
#include <glm/gtx/norm.hpp> // for length2

Normal::Normal() : m_n(0.0, 0.0, 0.0) {}

Normal::Normal(double x, double y, double z) : m_n(x, y, z) {}

double Normal::norm() const {
    return glm::length(m_n);
}

double Normal::squareNorm() const {
    return glm::length2(m_n);
}

Normal Normal::normalize() const {
    return Normal(glm::normalize(m_n));
}