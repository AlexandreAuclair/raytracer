#include "Ray.h"

Ray::Ray()
    : m_o(0, 0, 0), m_d(0, 0, -1),
    m_depth(0), m_mint(1e-4), m_maxt(1e30) {
}

Ray::Ray(const Point& o, const Vector& d, int depth, double mint, double maxt)
    : m_o(o), m_d(d.normalize()),
    m_depth(depth), m_mint(mint), m_maxt(maxt) {
}

Point Ray::at(double t) const {
    return m_o + m_d * t;
}