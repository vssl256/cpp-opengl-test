#pragma once

#include "Mesh.h"

#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Object {
		mat4 model_{ 1.0f };
	public:
		Object( Mesh* mesh, vec3 pos, vec3 s );
		mat4 getModel() const;
		Mesh* mesh;
	};
}
