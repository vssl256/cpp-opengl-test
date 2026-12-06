#pragma once

#include "Object.h"
#include "Camera.h"

#include <vector>
#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Renderer {
		std::vector<Object> objects_;
		std::vector<Object>& uiObjects_;
		Camera* camera_;
	public:
		Renderer( Camera* camera, std::vector<Object> objects, std::vector<Object>& uiObjects );
		void render();
		void renderUI();
	};
}
