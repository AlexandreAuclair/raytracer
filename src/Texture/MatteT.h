#ifndef MATTET_H
#define MATTET_H

#include "./TextureDiffuse.h"

#include "../Material/Material.h"

class MatteT : public Material {
public:
	MatteT();
	
	RGBColor shade(Intersection & a_inter) const;
	
	void setKd(double kd) { m_textureDiffuseBRDF->setCoeff(kd); }
	void setCd(const std::shared_ptr<Texture> cd) { m_textureDiffuseBRDF->setTexture(cd); }
	
private:
	std::shared_ptr<TextureDiffuse> m_textureDiffuseBRDF;
};

#endif
