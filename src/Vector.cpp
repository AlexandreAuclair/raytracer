#include "Vector.h"
#include <glm/gtx/norm.hpp>  // for length2

Vector::Vector() : m_v(0.0, 0.0, 0.0) {}

Vector::Vector(glm::dvec3 v) : m_v(v) {}

Vector::Vector(double x, double y, double z) : m_v(x, y, z) {}

double Vector::norm() const {
    return glm::length(m_v);
}

double Vector::squareNorm() const {
    return glm::length2(m_v);
}

Vector Vector::normalize() const {
    return Vector(glm::normalize(m_v));
}