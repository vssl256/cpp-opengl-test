#pragma once

#include <glm/ext/vector_float3.hpp>

namespace Engine {
	class Triangle {
	public:
		glm::vec3 v1, v2, v3;
		Triangle( glm::vec3 v1, glm::vec3 v2, glm::vec3 v3 );
	};
}
