#pragma once

#include "Scene.h"
#include "Utils/Timer.h"

#include <vector>
#include <glm/glm.hpp>

using namespace glm;
struct Box {
	vec3 pos;
	vec3 size;
};

namespace Engine {
	class Physics {
		static constexpr vec3 gravity{ 0, -9.81f, 0 };
		static constexpr float epsilon{ 1e-4 };
		Scene& scene_;
		Utils::Timer& timer_;
		Player* player_;
		bool detectAABBCollision_( Object* dynamicObject, Object* staticObject, vec3& depth );
	public:
		Physics( Scene& scene, Utils::Timer& timer );
		void step( const double& fixedDt );
	};
}
