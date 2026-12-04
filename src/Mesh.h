#pragma once

#include "Triangle.h"
#include "Texture.h"
#include "Shader.h"
#include "Utils/File.h"
#include "Font.h"

#include <vector>

#include <glm/glm.hpp>

using namespace glm;

struct IVec3Comparator {
	bool operator()( const ivec3& a, const ivec3& b ) const {
		if ( a.x != b.x ) return a.x < b.x;
		if ( a.y != b.y ) return a.y < b.y;
		return a.z < b.z;
	}
};

namespace Engine {
	class Mesh {
        const char* modelPath_{ "assets/models/" };
		Texture* texture_;
		std::size_t indicesSize_{};
		Utils::File objFile_;

		unsigned int VAO_;
		unsigned int EBO_;
		void reloadVertexData_( const ObjData& obj );
		void initVertexData_( const ObjData& obj );
		void init_( std::vector<float> vertexData, std::vector<unsigned int> indices );
	public:
		Shader* shader;
		Mesh() = default;
		Mesh( const std::string& name, Shader* shader, Texture* texture );
		static Mesh textMesh( Font* font, const std::string& text ); 
		void draw() const;
		void reload();
	};
}
