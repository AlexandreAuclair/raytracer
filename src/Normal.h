#ifndef NORMAL_H
#define NORMAL_H

#include <glm/glm.hpp>

class Normal {
public:
    Normal();
    Normal(double x, double y, double z);

    double norm() const;
    double squareNorm() const;
    Normal normalize() const;

    // Accessors
    double x() const { return m_n.x; }
    double y() const { return m_n.y; }
    double z() const { return m_n.z; }

    const glm::dvec3& toGlm() const { return m_n; }

    // Operators
    Normal operator+(const Normal& other) const { return Normal(m_n + other.m_n); }
    Normal operator-(const Normal& other) const { return Normal(m_n - other.m_n); }
    Normal operator*(double scalar) const { return Normal(m_n * scalar); }

private:
    glm::dvec3 m_n;  // stored as glm::dvec3

    explicit Normal(const glm::dvec3& n) : m_n(n) {}
};

#endif