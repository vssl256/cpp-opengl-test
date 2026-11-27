#pragma once

#include "Triangle.h"
#include "Texture.h"
#include "Shader.h"

#include <vector>

#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Mesh {
		std::vector<Triangle> triangles_;
		Texture* texture_;
		std::vector<unsigned int> indices_;
		std::vector<float> vertexData_;
		std::vector<uvec3> faces_;

		unsigned int VAO_;
		unsigned int EBO_;
		void init_();
		void initVertexData_( std::vector<vec3> vertices, std::vector<vec2> uvs );
		unsigned int getIndex_( std::vector<uvec3> arr, uvec3 v );
	public:
		Shader* shader;
		Mesh( std::vector<vec3> vertices, std::vector<vec2> uvs, std::vector<uvec3> faces, Shader* shader, Texture* texture );
		void draw() const;
	};
}
