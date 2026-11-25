#pragma once

#include <glm/vec2.hpp>

#include "Shader.h"
#include "Texture.h"
#include <glm/ext/vector_float3.hpp>

namespace Engine {
	class Quad {
	    glm::vec3 pos_;
	    glm::vec2 size_;
	    unsigned int VAO_;
	    unsigned int EBO_;
	    void init();
	public:
		Shader* shader;
		Texture* texture;
		explicit Quad( float x, float y, float z, float width, float height, Shader* shader, Texture* texture );
	    void draw() const;
	};
}
