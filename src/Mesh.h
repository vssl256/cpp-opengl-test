#pragma once

#include "Triangle.h"
#include "Texture.h"
#include "Shader.h"

#include <vector>

namespace Engine {
	class Mesh {
		std::vector<Triangle> triangles_;
		Shader* shader_;
		Texture* texture_;
		std::vector<std::size_t> indices_;
		std::vector<float> vertices_;
		unsigned int VAO_;
		unsigned int EBO_;
		void init_();
		void initIndices_();
		void initVertices_();
	public:
		Mesh( std::vector<Triangle> triangles, Shader* shader, Texture* texture );
		void draw() const;
	};
}
