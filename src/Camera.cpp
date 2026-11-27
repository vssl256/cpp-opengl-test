#include "Camera.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Engine {
	Camera::Camera() {
		init_();
	}

	void Camera::init_() {
		view_ = translate( view_, vec3( 0.0f, 0.0f, -3.0f ) );
		projection_ = perspective( radians( 45.0f ), 800.0f / 600.0f, 0.1f, 100.0f );
	}

	void Camera::updateProjection( float aspectRatio ) {
		projection_ = perspective( radians( 45.0f ), aspectRatio, 0.1f, 100.0f );
	}

	void Camera::move( vec3 to ) {
		view_ = translate( view_, to );
	}

	void Camera::rot( float angle, vec3 axis ) {
		view_ = rotate( view_, radians( angle ), axis );
	}

	mat4 Camera::getProjection() {
		return projection_;
	}

	mat4 Camera::getView() {
		return view_;
	}
}
