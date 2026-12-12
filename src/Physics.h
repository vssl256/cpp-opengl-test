#pragma once

#include "Object.h"
#include "Player.h"

#include <vector>
#include <glm/glm.hpp>

using namespace glm;
struct Box {
	vec3 pos;
	vec3 size;
};

namespace Engine {
	class Physics {
		std::vector<Object*> staticObjects_;
		std::vector<Object*> dynamicObjects_;
		Player* player_;
	public:
		Physics( std::vector<Object*> objects, Player* player );
		void step();
	};
}
