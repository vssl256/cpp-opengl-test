#pragma once

#include "Triangle.h"
#include "Texture.h"
#include "Shader.h"
#include "Utils/File.h"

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
		std::vector<Triangle> triangles_;
		Texture* texture_;
		std::vector<unsigned int> indices_;
		std::vector<float> vertexData_;
		Utils::File meshObj_;

		unsigned int VAO_;
		unsigned int EBO_;
		void reloadVertexData_( const ObjData& obj );
		void initVertexData_( const ObjData& obj );
		void init_();
	public:
		Shader* shader;
		Mesh( const std::string& name, Shader* shader, Texture* texture );
		void draw() const;
		void reload();
	};

	class TextMesh : public Mesh {
		
	public:
		TextMesh();
	};
}
