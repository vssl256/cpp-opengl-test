#pragma once

#include <glm/glm.hpp>

using namespace glm;
struct Box {
	vec3 pos;
	vec3 size;
};

namespace Engine {
	class Physics {

	public:
		Physics(  );
		void step();
	};
}
