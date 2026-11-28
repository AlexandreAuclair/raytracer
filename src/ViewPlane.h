#ifndef VIEWPLANE_H
#define VIEWPLANE_H

#include "Sampler.h"

class ViewPlane {
public:
	ViewPlane();

	void setXRes(int a_xRes);
	void setYRes(int a_yRes);
	void setPixelSize(double a_pixelSize);
	void setGamma(double a_gamma);
	void setSampler(Sampler* sampler);
	void setNbSamples(int nb);

	int m_xRes;
	int m_yRes;
	double m_s;
	double m_gamma;
	double m_invGamma;
	int m_nbSamples;
	Sampler* m_pSampler;
};

#endif