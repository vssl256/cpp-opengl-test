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

struct Quad {
	vec2 vertices	[ 4 ];
	vec2 uvs		[ 4 ];
};

struct BoundingBox {
	vec3 min;
	vec3 max;
	unsigned int VBO{};
	unsigned int VAO{};
	unsigned int EBO{};

	void resize( vec3 size ) {
		this->min *= size;
		this->max *= size;
	}

	vec3 getCenter() const {
		return ( min + max ) * 0.5f;
	}

	vec3 getHalfExtents() const {
		return ( max - min ) * 0.5f;
	}
};

namespace Engine {
	class Mesh {
        const char* modelPath_{ "assets/models/" };
		std::size_t indicesSize_{};
		std::size_t vertexDataSize_{};
		Utils::File objFile_;
		Font* font_;

		unsigned int VBO_{};
		unsigned int VAO_{};
		unsigned int EBO_{};
		void reloadVertexData_( const ObjData& obj );
		void initVertexData_( const ObjData& obj );
		void init_( const std::vector<float>& vertexData, const std::vector<unsigned int>& indices );
		void loadTextMesh_( const std::string& text );
		void initTextVertexData_( const std::vector<Quad>& quads );
		void initText_( const std::vector<float>& vertexData, const std::vector<unsigned int>& indices );
		void initBoundingBox_();

		void purgeBuffers();
	public:
		Texture* texture;
		Shader* shader;
		BoundingBox bb;
		vec3 color{ vec3( 1.0f, 1.0f, 1.0f ) };
		Mesh() = default;
		Mesh( const std::string& name, Shader* shader, Texture* texture );
		Mesh( Font* font, const std::string& text ); 
		void draw() const;
		void drawBoundingBox() const;
		void reload();
		void reloadText( const std::string& text );
	};
}
