#ifndef PERFECTSPECULAR_H
#define PERFECTSPECULAR_H

#include "./BRDF.h"

class PerfectSpecular : public BRDF {

public:
	PerfectSpecular();
	
	virtual RGBColor fSample(const Intersection& inter, Vector& wi, const Vector& wo) const;
	
	void setCoeff(double a_k);
	void setColor(const RGBColor & a_c);

private:
	double m_k;
	RGBColor m_c;
};

#endif
