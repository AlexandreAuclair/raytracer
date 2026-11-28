#ifndef TEXTURE_H
#define TEXTURE_H

#include "../RGBColor.h"
#include "../Intersection.h"

class Texture {
public:
	Texture(){}

	virtual RGBColor getColor(const Intersection& inter) const = 0;

	virtual ~Texture() {}
};

#endif
