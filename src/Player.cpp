#include "Player.h"
#include "Camera.h"
#include "Mesh.h"
#include "Object.h"
#include "Window.h"
#include "debug.h"

#include <iostream>
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>

namespace Engine {
	Player::Player( Mesh* mesh, vec3 pos, Camera* cam ) :
	Object( mesh, pos, vec3( 1.0f ), Type::DYNAMIC ),
	cam( cam )
	{
		cam->updateView( pos );
	}

	void Player::move( vec3 to )
	{
		Object::move( to );
		cam->updateView( to );
	}

	void Player::processMovement( Window* win, double dt )
	{
		const float camSpeed = speed * dt;
		vec3 direction( 0.0f );

		if ( win->isKeyPressed( GLFW_KEY_W ) )
			direction += cam->getFront();

		if ( win->isKeyPressed( GLFW_KEY_S ) )
			direction -= cam->getFront();

		if ( win->isKeyPressed( GLFW_KEY_A ) )
			direction -= cam->getRight();

		if ( win->isKeyPressed( GLFW_KEY_D ) )
			direction += cam->getRight();

		direction.y = 0.0f;
		
		if ( win->isKeyPressed( GLFW_KEY_SPACE ) )
			direction += cam->getUp();

		if ( win->isKeyPressed( GLFW_KEY_LEFT_SHIFT ) )
			direction -= cam->getUp();

		if ( length( direction ) == 0 ) return;
		direction = normalize( direction );
		move( direction * camSpeed );
	}
}
