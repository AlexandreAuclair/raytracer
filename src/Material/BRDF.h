#ifndef BRDF_H
#define BRDF_H

#include "../Intersection.h"
#include "../Vector.h"

class BRDF {
public:
	BRDF();

	virtual RGBColor f(const Intersection& inter, const Vector& wi, const Vector& wo) const;

	virtual RGBColor fSample(const Intersection& inter, Vector& wi, const Vector& wo) const;
};

#endif