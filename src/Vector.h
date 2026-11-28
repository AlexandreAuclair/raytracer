#ifndef VECTOR_H
#define VECTOR_H

#include <glm/glm.hpp>
#include <iostream>

class Vector {
public:
    Vector();
    Vector(glm::dvec3 v);
    Vector(double x, double y, double z);

    double norm() const;
    double squareNorm() const;
    Vector normalize() const;

    double x() const { return m_v.x; }
    double y() const { return m_v.y; }
    double z() const { return m_v.z; }

    const glm::dvec3& toGlm() const { return m_v; }

    Vector operator+(const Vector& other) const { return Vector(m_v + other.m_v); }
    Vector operator-(const Vector& other) const { return Vector(m_v - other.m_v); }
    Vector operator*(double scalar) const { return Vector(m_v * scalar); }
    Vector operator*(const Vector& other) const { return Vector(m_v * other.m_v); }
    Vector operator/(double scalar) const { return Vector(m_v / scalar); }
    double operator[](int i) const {
        switch (i) {
        case 0: return m_v.x;
        case 1: return m_v.y;
        case 2: return m_v.z;
        default: throw std::out_of_range("Invalid Vector index");
        }
    }
    Vector operator-() const {
        return Vector(-m_v.x, -m_v.y, -m_v.z);
    }

private:
    glm::dvec3 m_v;
};



#endif