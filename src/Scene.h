#pragma once

#include "Object.h"
#include "Player.h"
#include "Shader.h"
#include "Texture.h"
#include "Mesh.h"

#include <vector>
#include <unordered_set>

namespace Engine {
	class Scene {
		std::unordered_set<Shader*> uniqueShaders_;
		std::unordered_set<Texture*> uniqueTextures_;
		std::unordered_set<Mesh*> uniqueMeshes_;
	public:
		Scene( std::vector<Object*> objects, Player* player );
		void reload();
		Player* player;
		std::vector<Object*> staticObjects;
		std::vector<Object*> dynamicObjects;
		std::vector<Object*> uiObjects;
	};
}
