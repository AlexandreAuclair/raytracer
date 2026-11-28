#include "BRDF.h"

BRDF::BRDF() {}

// version par défaut : ne contribue pas
RGBColor BRDF::f(const Intersection& inter, const Vector& wi, const Vector& wo) const {
    return RGBColor(0, 0, 0);
}

// version par défaut : retourne 0 et ne change pas wi
RGBColor BRDF::fSample(const Intersection& inter, Vector& wi, const Vector& wo) const {
    wi = Vector(0, 0, 0); // pas obligatoire, mais safe
    return RGBColor(0, 0, 0);
}