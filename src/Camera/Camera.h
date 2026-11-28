#ifndef CAMERA_H
#define CAMERA_H

#include "../Point.h"
#include "../World.h"

#include <memory>

class Camera {
public:
	Camera(){}

	void setCenter(const Point& p) {
		m_center = p;
	}

	void setLookAt(const Point& p) {
		m_lookAt = p;
	}

	void setUpVector(const Vector& v) {
		m_up = v;
	}

	virtual void buildCCS();

	virtual void renderScene(const std::shared_ptr<World> pWorld, const std::string& filename) const = 0;

protected:
	Point m_center, m_lookAt;
	Vector m_u, m_v, m_w, m_up;
};

#endif