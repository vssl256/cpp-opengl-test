#include "Player.h"
#include "Camera.h"

#include <glm/glm.hpp>

namespace Engine {
	Player::Player( Camera* cam, vec3 pos ) :
	cam_( cam ), pos( pos )
	{
		cam_->pos += pos;
	}
}
