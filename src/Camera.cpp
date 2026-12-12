#include "Camera.h"

#include <iostream>
#include <algorithm>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#define SENSITIVITY 0.25f

namespace Engine {
	Camera::Camera( vec3 position ) :
   	position_( position )
	{
		init_();
	}

	void Camera::init_() {
		view_ = lookAt( position_, position_ + front_, up_ );
		projection_ = perspective( radians( 70.0f ), 800.0f / 600.0f, 0.1f, 100.0f );
		ortho_ = ortho( 0.0f, 800.0f, 600.0f, 0.0f, -1.0f, 1.0f );
	}

	void Camera::updateProjection( float aspectRatio ) {
		projection_ = perspective( radians( 70.0f ), aspectRatio, 0.1f, 100.0f );
	}

	void Camera::updateOrtho( int width, int height ) {
		ortho_ = ortho( 0.0f, ( float )width, ( float )height, 0.0f, -1.0f, 1.0f );
	}

	void Camera::move( vec3 to ) {
		//view_ = translate( view_, to );
		position_ += to;
		view_ = lookAt( position_, position_ + front_, up_ );
	}

	void Camera::setPos( vec3 pos )
	{
		position_ = pos;
		view_[ 3 ] = vec4( pos, 1.0f );
	}

	void Camera::updateView( vec3 positionOffset ) {
		position_ += positionOffset;
		view_ = lookAt( position_, position_ + front_, up_ );
	}

	void Camera::rotate( vec2 cursorOffset ) {
		cursorOffset *= SENSITIVITY;
		yaw_ 	+= cursorOffset.x;
		pitch_ 	+= cursorOffset.y;
		
		pitch_ = std::clamp( pitch_, -89.0f, 89.0f );

		vec3 direction{};
		direction.x = sin( radians( yaw_ ) ) * cos( radians( pitch_ ) );
		direction.y = sin( radians( pitch_ ) );
		direction.z = -cos( radians( yaw_ ) ) * cos( radians( pitch_ ) );
		front_		= normalize( direction );
	}

	const mat4& Camera::getProjection() { return projection_; }

	const mat4& Camera::getOrtho() { return ortho_; }

	const mat4& Camera::getView() { return view_; }

	const vec3& Camera::getPosition() { return position_; }

	const vec3& Camera::getFront() { return front_; }

	const vec3& Camera::getUp() { return up_; }

	vec3 Camera::getRight() { return cross( getFront(), getUp() ); }
}
