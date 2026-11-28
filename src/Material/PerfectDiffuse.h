#ifndef PERFECTDIFFUSE_H
#define PERFECTDIFFUSE_H

#include "./BRDF.h"

class PerfectDiffuse : public BRDF {
public:
	PerfectDiffuse();

	virtual RGBColor f(const Intersection& inter, const Vector& wi, const Vector& wo) const;

	void setCoeff(const double k) { m_k = k; }
	void setColor(const RGBColor& c) { m_c = c; }

private:
	double m_k;
	RGBColor m_c;
};

#endif