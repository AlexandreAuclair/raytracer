#ifndef LIGHT_H
#define LIGHT_H

#include "../Point.h"
#include "../RGBColor.h"
#include "../Intersection.h"
#include <algorithm>

class Light {
public:
    Light() {}

    ~Light() {}

    // Retourne la contribution de la lumière pour un point
    virtual RGBColor getRadiance(const Intersection& inter) const = 0;

    virtual Point getPosition() const = 0;

    virtual Vector getDirection(const Intersection& inter) const = 0;
};

#endif

