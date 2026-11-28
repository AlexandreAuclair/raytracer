#ifndef GRID_ACCELERATOR_H
#define GRID_ACCELERATOR_H

#include "Accelerator.h"
#include <glm/glm.hpp>
#include <unordered_map>

class GridAccelerator : public Accelerator {
public:
    GridAccelerator(const std::vector<std::shared_ptr<Shape>>& objects);
    ~GridAccelerator() override = default;

    AABB objectBound() const;
    AABB worldBound() const;

    bool intersect(const Ray& ray, double& t, Intersection& inter) const override;

    AABB transformAABB(const AABB& localBox, const Transform& tr);

    double faceCoordinate(int cell, int step, int axis) const;

private:
    // ---- Classe interne : cellule ----
    class Cell {
    public:
        Cell() = default;

        void addObject(const std::shared_ptr<Shape>& obj) {
            m_objects.push_back(obj);
        }

        unsigned long size() const {
            return m_objects.size();
        }

        bool intersect(const Ray& ray, double& t, Intersection& inter) const{
            bool hit = false;
            double mint = std::numeric_limits<double>::infinity();
            Intersection tmpInter(inter);
            double tmpT;

            for (size_t i = 0; i < m_objects.size(); ++i) {
                if (m_objects[i]->intersect(ray, tmpT, tmpInter)) {
                    if (tmpT < mint) {
                        mint = tmpT;
                        inter = tmpInter;
                        t = mint;
                        hit = true;
                    }
                }
            }
            return hit;
        }

    private:
        std::vector<std::shared_ptr<Shape>> m_objects;
    };

    // ---- Fonctions utilitaires ----
    int spaceToCell(const Point& p, int axis) const;
    double cellToSpace(int p, int axis) const;

    // ---- Données membres ----
    int m_nCells[3];       // Nombre de cellules sur X, Y, Z
    AABB m_bb;             // Boîte englobante globale
    Vector m_cellWidth;    // Taille d’une cellule
    Vector m_invCellWidth; // Inverse pour conversions rapides
    std::vector<Cell> m_cells; // Grille de cellules
};

#endif
