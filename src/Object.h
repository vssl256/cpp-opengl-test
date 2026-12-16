#pragma once

#include "Mesh.h"

#include <glm/glm.hpp>

enum class Type {
	STATIC,
	DYNAMIC,
	UI
};

using namespace glm;
namespace Engine {
	class Object {
		mat4 model_{ 1.0f };
	public:
		Mesh* mesh;
		Type type;
		vec3 pos{};
		Object( Mesh* mesh, vec3 pos, vec3 s, Type type );
		mat4 getModel() const;
		void updatePosition( vec3 newPos );
		void move( vec3 v );
		void updateModel();
	};
}
