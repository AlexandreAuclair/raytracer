#include "PointLight.h"
PointLight::PointLight() : Light(),	ls(1.0), color(RGBColor(255, 255, 255)), pos(Point(0.0, 0.0, 0.0))
{
}
PointLight::PointLight(double ls, const RGBColor color, const Point& pos) : Light(), ls(ls), color(color), pos(pos)
{
}
PointLight::~PointLight()
{
}
Vector PointLight::getDirection(const Intersection& a_inter) const
{
	return ((pos - a_inter.hitPoint).normalize());
}