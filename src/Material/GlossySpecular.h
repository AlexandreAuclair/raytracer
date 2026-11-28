#ifndef GLOSSYSPECULAR_H
#define GLOSSYSPECULAR_H

#include "./BRDF.h"

#include <glm/glm.hpp>

class GlossySpecular : public BRDF {
public:
	GlossySpecular() : m_k(0.0), m_exp(1.0) {}

	virtual RGBColor f(const Intersection& inter, const Vector& wi, const Vector& wo) const {
        Vector n = inter.normal.normalize();
        Vector woNorm = wo.normalize();
        Vector wiNorm = wi.normalize();

        // Reflection direction r = -wo + 2(n·wo)n
        double ndotwo = glm::dot(n.toGlm(), woNorm.toGlm());
        Vector r = -woNorm + n * (2.0 * ndotwo);
        r.normalize();

        // r · wi
        double rdotwi = glm::dot(r.toGlm(), wiNorm.toGlm());

        if (rdotwi > 0.0) {
            double spec = m_k * std::pow(rdotwi, m_exp);
            return RGBColor(spec, spec, spec);
        }

        return RGBColor(0.0, 0.0, 0.0);
    }

	void setCoeff(double k) { m_k = k; }
	void setExponent(double exp) { m_exp = exp; }

private:
	double m_k;
	double m_exp;
};

#endif