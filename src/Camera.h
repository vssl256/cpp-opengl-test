#pragma once

#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Camera {
		mat4 projection_{ 1.0f };
		mat4 ortho_{ 1.0f };
		mat4 view_{ 1.0f };
		vec3 up_{ 0.0f, 1.0f, 0.0f };
		vec3 front_{ 0.0f, 0.0f, -1.0f };
		vec3 position_;
		float pitch_{};
		float yaw_{};
		float sensitivity{ 0.01f };
		void init_();
	public:
		Camera( vec3 position );
		void move( vec3 to );
		void setPos( vec3 pos );
		void updateView( vec3 positionOffset );
		void rotate( vec2 cursorOffset );
		void updateProjection( float aspectRatio );
		void updateOrtho( int width, int height );
		const mat4& getProjection();
		const mat4& getOrtho();
		const mat4& getView();
		const vec3& getPosition();
		const vec3& getFront();
		const vec3& getUp();
		vec3 getRight();
	};
}
