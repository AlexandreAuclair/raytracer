#ifndef POINTLIGHT_H
#define POINTLIGHT_H

#include "Light.h"

class PointLight : public Light {
public:
	PointLight();
	PointLight(double ls, const RGBColor color, const Point& pos);

	~PointLight();

	Vector getDirection(const Intersection& inter) const override;
	RGBColor getRadiance(const Intersection& inter) const override;

	Point getPosition() const override;

private:
	double ls;
	RGBColor color;
	Point pos;
};

inline RGBColor PointLight::getRadiance(const Intersection& inter) const {
	return ls * color;
}

inline Point PointLight::getPosition() const {
	return pos;
}

#endif