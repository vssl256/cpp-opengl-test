#pragma once

#include "Scene.h"

#include <vector>
#include <glm/glm.hpp>

using namespace glm;
struct Box {
	vec3 pos;
	vec3 size;
};

namespace Engine {
	class Physics {
		Scene& scene_;
		Player* player_;
	public:
		Physics( Scene& scene );
		void step();
	};
}
