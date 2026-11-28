#ifndef WORLD_H
#define WORLD_H

#include <string>
#include <vector>
#include <memory>

#include "ViewPlane.h"
#include "RGBColor.h"
#include "Shape/Shape.h"
#include "Light/Light.h"
#include "Accelerator/GridAccelerator.h"

class Tracer;
class Camera;

class World {
public:
	World();

	void build();

	ViewPlane m_vp;
	RGBColor m_backgroundColor;

	std::vector<std::shared_ptr<Shape>> m_objects;
	std::vector<std::shared_ptr<Light>> m_Lights;
	std::unique_ptr<GridAccelerator> m_accel;

	Tracer* m_pTracer;
	std::shared_ptr<Camera> m_pCamera;
};

#endif


