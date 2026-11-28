#include <iostream>

#include "src/World.h"
#include "src/Camera/Camera.h"

int main() {
	std::shared_ptr<World> wp(new World());
	wp->build();
	wp->m_pCamera->renderScene(wp,"output");
	return 0;
}