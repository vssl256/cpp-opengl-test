#pragma once

#include "Camera.h"
#include "Mesh.h"
#include "Object.h"
#include "Window.h"

#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Player : public Object {
	public:
		Player( Mesh* mesh, vec3 pos, Camera* cam );
		Camera* cam;
		float speed = 3.0f;
		void processMovement( Window* win, double dt );
		void move( vec3 to ) override;
	};
}
