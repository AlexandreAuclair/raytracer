#ifndef SHAPE_H
#define SHAPE_H

#include <vector>
#include <memory>

#include "../Ray.h"
#include "../Intersection.h"
#include "../AABB.h"
#include "../Transformation/Transform.h"
#include "../Material/Material.h"

class Shape {
public:
    virtual ~Shape() = default;

    // Intersection rayon-objet
    virtual bool intersect(const Ray& ray, double& t, Intersection& inter) const = 0;

    // Volume englobant (AABB)
    virtual AABB boundingBox() const = 0;

    // Aire de l’objet
    virtual double area() const = 0;

    // Transformation (translation, rotation, scaling)
    virtual void setTransform(const Transform& t) { m_transform = t; }
    Transform getTransform() { return m_transform; }

    void setColor(const RGBColor& c) { m_color = c; }
    virtual RGBColor getColor() const { return m_color; }
    void setMaterial(const std::shared_ptr<Material>& mat) {
        m_material = mat;
    }

    std::shared_ptr<Material> getMaterial() const {
        return m_material;
    }

    virtual void refine(std::vector<std::shared_ptr<Shape>>& refined) const {
        refined.push_back(std::shared_ptr<Shape>(const_cast<Shape*>(this)));
    }

    virtual bool isPrimitive() const { return true; }

protected:
    Transform m_transform;
    RGBColor m_color;
    std::shared_ptr<Material> m_material;
};

#endif