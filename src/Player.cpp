#include "Player.h"
#include "Camera.h"
#include "Mesh.h"
#include "Object.h"
#include "debug.h"

#include <iostream>
#include <glm/glm.hpp>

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
}
