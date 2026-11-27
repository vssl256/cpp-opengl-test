#pragma once

#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Camera {
		mat4 projection_{ 1.0f };
		mat4 view_{ 1.0f };
		void init_();
	public:
		Camera(  );
		void move( vec3 to );
		void rot( float angle, vec3 axis );
		void updateProjection( float aspectRatio );
		mat4 getProjection();
		mat4 getView();
	};
}
