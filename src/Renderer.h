#pragma once

#include "Object.h"
#include "Camera.h"

#include <vector>
#include <functional>
#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Renderer {
		std::vector<std::reference_wrapper<Object>> objects_;
		std::vector<std::reference_wrapper<Object>> dynamicObjects_;
		std::vector<std::reference_wrapper<Object>> staticObjects_;
		std::vector<std::reference_wrapper<Object>> uiObjects_;
		Camera* camera_;
	public:
		Renderer( Camera* camera, std::vector<std::reference_wrapper<Object>> objects );
		void render();
		void renderUI();
	};
}
