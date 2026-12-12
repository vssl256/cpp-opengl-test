#include "Player.h"
#include "Camera.h"

#include <glm/glm.hpp>

namespace Engine {
	Player::Player( Camera* cam, vec3 pos ) :
	cam( cam ), pos( pos )
	{
		cam->pos += pos;
	}
}
