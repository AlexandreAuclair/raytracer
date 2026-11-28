#ifndef MIRROR_H
#define MIRROR_H

#include "Phong.h"
#include "./PerfectSpecular.h"

class Mirror : public Phong {
public:
	Mirror();

	RGBColor shade(Intersection& inter) const;

	void setKr(double a_kr);
	void setCr(const RGBColor& a_cr);

private:
	std::shared_ptr<PerfectSpecular> m_perfectSpecularBRDF;
};

#endif
