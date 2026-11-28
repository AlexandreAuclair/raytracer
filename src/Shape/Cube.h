#ifndef CUBE_H
#define CUBE_H

#include "Shape.h"

#include "../Point.h"
#include "../Normal.h"
#include "../Ray.h"
#include "../Intersection.h"
#include "../AABB.h"

class Cube : public Shape {
public:
    Cube( const double& s, const RGBColor& color = RGBColor(255, 255, 255));

    bool intersect(const Ray& ray, double& t, Intersection& inter) const override;
    AABB boundingBox() const override;
    double area() const override;

private:
    glm::dvec3 faceNormal(const glm::dvec3& localHit) const;
    void computeUV(const glm::dvec3& localHit, Intersection& inter) const;

    double m_size;
};

#endif
