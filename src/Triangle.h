#pragma once

#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float2.hpp>

using glm::vec3;
using glm::vec2;
namespace Engine {
	class Triangle {
	public:
		vec3 v1, v2, v3;
		vec2 u1, u2, u3;
		Triangle( vec3 v1, vec3 v2, vec3 v3,
				  vec2 u1, vec2 u2, vec2 u3 );
	};
}
