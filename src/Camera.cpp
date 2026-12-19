#include "Camera.h"

#include <iostream>
#include <algorithm>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#define SENSITIVITY 0.25f

namespace Engine {
	Camera::Camera( vec3 position ) :
   	pos( position )
	{
		init_();
	}

	void Camera::init_() {
		view_ = lookAt( pos, pos + front_, up_ );
		projection_ = perspective( radians( 70.0f ), 800.0f / 600.0f, 0.1f, 100.0f );
		projectionView_ = projection_ * view_;
		ortho_ = ortho( 0.0f, 800.0f, 600.0f, 0.0f, -1.0f, 1.0f );
	}

	void Camera::updateProjection( float aspectRatio ) {
		projection_ = perspective( radians( 70.0f ), aspectRatio, 0.1f, 100.0f );
		projectionView_ = projection_ * view_;
	}

	void Camera::updateView( vec3 positionOffset ) {
		pos += positionOffset;
		view_ = lookAt( pos, pos + front_, up_ );
		projectionView_ = projection_ * view_;
	}

	void Camera::updateOrtho( int width, int height ) {
		ortho_ = ortho( 0.0f, ( float )width, ( float )height, 0.0f, -1.0f, 1.0f );
	}

	void Camera::move( vec3 to ) {
		//view_ = translate( view_, to );
		pos += to;
		view_ = lookAt( pos, pos + front_, up_ );
	}

	void Camera::setPos( vec3 newPos )
	{
		pos = newPos;
		view_ = lookAt( pos, pos + front_, up_ );
		projectionView_ = projection_ * view_;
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

	const mat4& Camera::getProjectionView() const { return projectionView_; }

	const mat4& Camera::getProjection() const { return projection_; }

	const mat4& Camera::getOrtho() const { return ortho_; }

	const mat4& Camera::getView() const { return view_; }

	const vec3& Camera::getPosition() const { return pos; }

	const vec3& Camera::getFront() const { return front_; }

	const vec3& Camera::getUp() const { return up_; }

	vec3 Camera::getRight() { return cross( getFront(), getUp() ); }
}
