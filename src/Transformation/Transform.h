#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>        

#include "../Ray.h"
#include "../Normal.h"

class Transform {
public:
    Transform() : m_matrix(1.0), m_invMatrix(1.0) {}

    static Transform translate(double x, double y, double z) {
        Transform t;
        t.m_matrix = glm::translate(glm::dmat4(1.0), glm::dvec3(x, y, z));
        t.m_invMatrix = glm::inverse(t.m_matrix);
        return t;
    }

    static Transform scale(double x, double y, double z) {
        Transform t;
        t.m_matrix = glm::scale(glm::dmat4(1.0), glm::dvec3(x, y, z));
        t.m_invMatrix = glm::inverse(t.m_matrix);
        return t;
    }

    static Transform rotateX(double angleDeg) {
        Transform t;
        double angleRad = glm::radians(angleDeg);
        t.m_matrix = glm::rotate(glm::dmat4(1.0), angleRad, glm::dvec3(1, 0, 0));
        t.m_invMatrix = glm::inverse(t.m_matrix);
        return t;
    }

    static Transform rotateY(double angleDeg) {
        Transform t;
        double angleRad = glm::radians(angleDeg);
        t.m_matrix = glm::rotate(glm::dmat4(1.0), angleRad, glm::dvec3(0, 1, 0));
        t.m_invMatrix = glm::inverse(t.m_matrix);
        return t;
    }

    static Transform rotateZ(double angleDeg) {
        Transform t;
        double angleRad = glm::radians(angleDeg);
        t.m_matrix = glm::rotate(glm::dmat4(1.0), angleRad, glm::dvec3(0, 0, 1));
        t.m_invMatrix = glm::inverse(t.m_matrix);
        return t;
    }

    static Transform rotate(double angleDeg, const Normal& axis) {
        Transform t;
        double angleRad = glm::radians(angleDeg);
        t.m_matrix = glm::rotate(glm::dmat4(1.0), angleRad, glm::normalize(axis.toGlm()));
        t.m_invMatrix = glm::inverse(t.m_matrix);
        return t;
    }

    glm::dvec3 applyPoint(const glm::dvec3& p) const {
        return glm::dvec3(m_matrix * glm::dvec4(p, 1.0));
    }

    glm::dvec3 applyVector(const glm::dvec3& v) const {
        return glm::dvec3(m_matrix * glm::dvec4(v, 0.0));
    }

    glm::dvec3 applyNormal(const glm::dvec3& n) const {
        return glm::dvec3(glm::transpose(m_invMatrix) * glm::dvec4(n, 0.0));
    }

    Ray applyRay(const Ray& r) const {
        return Ray(
            Point(applyPoint(r.m_o.toGlm())),
            Vector(applyVector(r.m_d.toGlm()))
        );
    }

    Ray applyInverseRay(const Ray& r) const {
        return Ray(
            Point(glm::dvec3(m_invMatrix * glm::dvec4(r.m_o.toGlm(), 1.0))),
            Vector(glm::dvec3(m_invMatrix * glm::dvec4(r.m_d.toGlm(), 0.0)))
        );
    }

    Transform operator*(const Transform& other) const {
        Transform t;
        // Composition des matrices : ATTENTION à l'ordre
        t.m_matrix = m_matrix * other.m_matrix;
        t.m_invMatrix = other.m_invMatrix * m_invMatrix;
        return t;
    }

private:
    glm::dmat4 m_matrix;
    glm::dmat4 m_invMatrix;
};

#endif