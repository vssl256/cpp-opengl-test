#pragma once

#include "Camera.h"
#include "Mesh.h"
#include "Object.h"

#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Player : public Object {
	public:
		Player( Mesh* mesh, vec3 pos, Camera* cam );
		void move( vec3 to ) override;
		Camera* cam;
	};
}
