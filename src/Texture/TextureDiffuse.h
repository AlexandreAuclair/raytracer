#ifndef TEXTUREDIFFUSE_H
#define TEXTUREDIFFUSE_H

#include "./Texture.h"
#include "../Material/BRDF.h"

#include <memory>

class TextureDiffuse : public BRDF {
public:
	TextureDiffuse();

	virtual RGBColor f(const Intersection& inter, const Vector& wi, const Vector& wo) const;

	void setCoeff(const double k) { m_k = k; }
	void setTexture(std::shared_ptr<Texture> tex) { m_texture = tex; }

private:
	double m_k;
	std::shared_ptr<Texture> m_texture;
};

#endif