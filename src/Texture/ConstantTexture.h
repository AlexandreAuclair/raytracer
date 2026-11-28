#ifndef CONSTANTTEXTURE_H
#define CONSTANTTEXTURE_H

#include "./Texture.h"

class ConstantTexture : public Texture {
public:
	ConstantTexture();

	void setColor(const RGBColor & a_color);
	RGBColor getColor(const Intersection & a_inter) const;

private:
	RGBColor m_color;
};

#endif