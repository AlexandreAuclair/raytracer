#include "Point.h"

Point::Point() : m_p(0.0, 0.0, 0.0) {}

Point::Point(glm::dvec3 p) : m_p(p) {}

Point::Point(double x, double y, double z) : m_p(x, y, z) {}

double Point::distance(const Point& a_p2) const {
    return glm::distance(m_p, a_p2.m_p);
}