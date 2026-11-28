#ifndef PHONG_H
#define PHONG_H

#include "./Material.h"
#include "./PerfectDiffuse.h"
#include "./GlossySpecular.h"

class Phong : public Material {
public:
	Phong();

	RGBColor shade(Intersection& inter) const;

	void setKd(double kd);
	void setCd(const RGBColor& cd);
	void setKs(double ks);
	void setExponent(double exp);

private:
	std::shared_ptr<PerfectDiffuse> m_diffuseBRDF;
	std::shared_ptr<GlossySpecular> m_glossySpecularBRDF;
};

#endif