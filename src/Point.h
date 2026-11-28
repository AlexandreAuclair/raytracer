#ifndef POINT_H
#define POINT_H

#include <glm/glm.hpp>
#include <iostream>

#include "Vector.h"

class Point {
public:
    Point();
    Point(glm::dvec3 p);
    Point(double x, double y, double z);

    double distance(const Point& a_p2) const;

    double x() const { return m_p.x; }
    double y() const { return m_p.y; }
    double z() const { return m_p.z; }

    const glm::dvec3& toGlm() const { return m_p; }

    Point operator+(const Vector& v) const { return Point(m_p + v.toGlm()); }
    Point operator-(const Vector& v) const { return Point(m_p - v.toGlm()); }
    Vector operator-(const Point& p) const { return Vector(m_p - p.m_p); }
    double operator[](int i) const {
        switch (i) {
        case 0: return m_p.x;
        case 1: return m_p.y;
        case 2: return m_p.z;
        default: throw std::out_of_range("Invalid Point index");
        }
    }

private:
    glm::dvec3 m_p;
};

#endif