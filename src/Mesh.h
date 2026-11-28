#pragma once

#include "Triangle.h"
#include "Texture.h"
#include "Shader.h"
#include "Utils/File.h"

#include <vector>

#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
	class Mesh {
        const char* modelPath_{ "assets/models/" };
		std::vector<Triangle> triangles_;
		Texture* texture_;
		std::vector<unsigned int> indices_;
		std::vector<float> vertexData_;
		std::vector<ivec3> faces_;
		Utils::File meshObj;

		unsigned int VAO_;
		unsigned int EBO_;
		void init_();
		void reloadVertexData_( std::vector<vec3> vertices, std::vector<vec2> uvs );
		void initVertexData_( std::vector<vec3> vertices, std::vector<vec2> uvs );
		unsigned int getIndex_( std::vector<ivec3> arr, ivec3 v );
	public:
		Shader* shader;
		Mesh( std::vector<vec3> vertices, std::vector<vec2> uvs, std::vector<ivec3> faces, Shader* shader, Texture* texture );
		Mesh( const std::string& name, Shader* shader, Texture* texture );
		void draw() const;
		void reload();
	};
}
