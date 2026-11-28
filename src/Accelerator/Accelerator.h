#ifndef ACCELERATOR_H
#define ACCELERATOR_H

#include <iostream>
#include <vector>
#include <memory>

#include "../Shape/Shape.h"
#include "../RGBColor.h"

class Accelerator : public Shape {
public:
    Accelerator() = default;
    virtual ~Accelerator() = default;

    // Un accélérateur n'est pas une primitive
    bool isPrimitive() const override { return false; }

    // On ne fait pas d'intersection directe sur l'accélérateur
    bool intersect(const Ray&, double&, Intersection&) const override { return false; }

    // Couleur non définie
    RGBColor getColor() const { return RGBColor(0, 0, 0); }

    // Raffine récursivement les objets
    virtual void refine(std::vector<std::shared_ptr<Shape>>& refined) const override {
        for (const auto& obj : m_objects) {
            if (obj->isPrimitive()) {
                refined.push_back(obj);
            }
            else {
                obj->refine(refined);
            }
        }
    }

    // Permet d’ajouter un objet
    void addObject(const std::shared_ptr<Shape>& obj) {
        m_objects.push_back(obj);
    }

    // Permet de récupérer la boîte englobante totale
    AABB boundingBox() const override {
        if (m_objects.empty()) return AABB();

        AABB box = m_objects[0]->boundingBox();
        for (size_t i = 1; i < m_objects.size(); ++i) {
            box = AABB::combine(box, m_objects[i]->boundingBox());
        }
        return box;
    }

    // Aire totale (optionnelle)
    double area() const override {
        double total = 0.0;
        for (const auto& obj : m_objects)
            total += obj->area();
        return total;
    }

protected:
    std::vector<std::shared_ptr<Shape>> m_objects;
};

#endif
