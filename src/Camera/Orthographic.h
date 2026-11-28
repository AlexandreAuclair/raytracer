#ifndef ORTHOGRAPHIC_H
#define ORTHOGRAPHIC_H

#include "./Camera.h"

class Orthographic : public Camera {
public:
	Orthographic() : m_d(100.0), m_zoom(1.0)
	{
	}

	Orthographic(const Orthographic& ortho) : Camera(ortho),
		m_d(ortho.m_d),
		m_zoom(ortho.m_zoom),
		m_direction(ortho.m_direction)
	{
	}

	~Orthographic() {}

	Orthographic& operator=(const Orthographic& dist) {
		if (this == &dist) return *this;

		Camera::operator=(dist);
		m_d = dist.m_d;
		m_zoom = dist.m_zoom;
		m_direction = dist.m_direction;

		return *this;
	}

	void setViewPlaneDistance(double pos) {
		m_d = pos;
	}

	void setZoom(double zoom) {
		m_zoom = zoom;
	}

	void setDirection(const Vector& dir) {
		m_direction = dir;
	}

	void buildCCS() {
		Camera::buildCCS();
		m_direction = -m_w;
	}

	virtual void renderScene(const std::shared_ptr<World> pWorld, const std::string& filename) const;

private:
	double m_d, m_zoom;
	Vector m_direction;
};

#endif
