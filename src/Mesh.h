#pragma once

#include "Triangle.h"
#include "Texture.h"
#include "Shader.h"

#include <vector>

#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_uint3.hpp>

using glm::vec3;
using glm::vec2;
using glm::uvec3;
namespace Engine {
	class Mesh {
		std::vector<Triangle> triangles_;
		Shader* shader_;
		Texture* texture_;
		std::vector<unsigned int> indices_;
		std::vector<float> vertexData_;
		std::vector<uvec3> faces_;

		unsigned int VAO_;
		unsigned int EBO_;
		void init_();
		void initVertexData_( std::vector<vec3> vertices, std::vector<vec2> uvs );
		void initIndices_();
		void initVertices_();
		void initTriangles_();
		bool contains_( std::vector<uvec3> arr, uvec3 v );
		int getIndex_( std::vector<uvec3> arr, uvec3 v );
	public:
		Mesh( std::vector<Triangle> triangles, Shader* shader, Texture* texture );
		Mesh( std::vector<vec3> vertices, std::vector<vec2> uvs, std::vector<uvec3> faces, Shader* shader, Texture* texture );
		void draw() const;
	};
}
