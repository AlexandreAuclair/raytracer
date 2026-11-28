#ifndef MATTE_H
#define MATTE_H

#include "./Material.h"
#include "./PerfectDiffuse.h"

class Matte : public Material {
public:
	Matte();

	RGBColor shade(Intersection& inter) const;

	void setKd(double kd) { m_diffuseBRDF->setCoeff(kd); }
	void setCd(const RGBColor& cd) { m_diffuseBRDF->setColor(cd); }

private:
	std::shared_ptr<PerfectDiffuse> m_diffuseBRDF;
};

#endif