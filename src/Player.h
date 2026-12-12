#pragma once

#include "Camera.h"
#include "Mesh.h"

#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Player {
		Camera* cam_;
	public:
		Player( Camera* cam, vec3 pos );
		vec3 pos;
		BoundingBox bb;
	};
}
