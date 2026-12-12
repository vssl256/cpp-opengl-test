#pragma once

#include "Camera.h"
#include "Mesh.h"

#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Player {
	public:
		Player( Camera* cam, vec3 pos );
		Camera* cam;
		vec3 pos;
		BoundingBox bb;
	};
}
