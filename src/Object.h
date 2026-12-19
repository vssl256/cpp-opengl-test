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
		vec3 defPos_{};
		vec3 defVel_{};
		vec3 defAcc_{};
		mat4 model_{ 1.0f };
	public:
		Mesh* mesh;
		Type type;
		vec3 pos{};
		vec3 size{};
		vec3 velocity{};
		vec3 acceleration{};
		bool onGround{ false };
		double fallStart{};
		double fallTime{};
		
		Object( Mesh* mesh, vec3 pos, vec3 s, Type type );
		mat4 getModel() const;
		void reset();
		void setPosition( vec3 newPos );
		virtual void move( vec3 v );
		void updateModel();
	};
}
