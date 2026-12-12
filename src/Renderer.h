#pragma once

#include "Object.h"
#include "Camera.h"
#include "Scene.h"

#include <vector>
#include <functional>
#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Renderer {
		Scene& scene_;
	public:
		Renderer( Scene& scene );
		void render();
		void renderUI();
	};
}
