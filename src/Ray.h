#ifndef RAY_H
#define RAY_H

#include "Point.h"
#include "Vector.h"
#include "Image.h"

class Ray {
public:
	Ray();
	Ray(const Point& o, const Vector& d, int depth = 0,
		double mint = 1e-4, double maxt = 1e30);

	Point at(double t) const;

	Point m_o;
	Vector m_d;
	int m_depth;
	double m_mint;
	double m_maxt;
};

#endif