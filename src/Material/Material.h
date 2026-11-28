#ifndef MATERIAL_H
#define MATERIAL_H

#include "../Intersection.h"

#include <memory>

class Material : public std::enable_shared_from_this<Material> {
public:
	Material(){}

	virtual RGBColor shade(Intersection& inter) const = 0;
};

#endif