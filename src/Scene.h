#pragma once

#include "Object.h"
#include "Player.h"

#include <vector>

namespace Engine {
	class Scene {

	public:
		Scene( std::vector<Object*> objects, Player* player );
		Player* player;
		std::vector<Object*> staticObjects;
		std::vector<Object*> dynamicObjects;
		std::vector<Object*> uiObjects;
	};
}
