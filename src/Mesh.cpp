#include "Mesh.h"
#include "Triangle.h"
#include "Shader.h"
#include "Texture.h"
#include "Utils/File.h"
#include "Font.h"

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <glm/glm.hpp>
#include "glad/glad.h"
#include <GLFW/glfw3.h>

namespace Engine {
	Mesh::Mesh( const std::string& name, Shader* shader, Texture* texture ) :
   	shader( shader ), texture_( texture )
	{
		objFile_ = Utils::File( modelPath_, ( name + ".obj" ).c_str() );
		ObjData objData = objFile_.parseObj();

		initVertexData_( objData );
	}

	struct Quad {
		std::vector<vec2> points;
	};

	Mesh Mesh::textMesh( Font* font, const std::string& text ) 
	{
		std::vector<Quad> quads;
		std::size_t x{};
		std::size_t y{};
		for ( const auto& c : text ) {
			std::vector<vec2> quad;
			Glyph glyph = font->getChar( c );
			quad.insert( quad.end(), {
				vec2(  ),
				vec2(  ),
				vec2(  ),
				vec2(  )
			} );
			Quad quad{  }
			quads.insert( quad );
			x += glyph.width + glyph.xadvance;
			
		}
		return Mesh{};
	}

	void Mesh::reload()
	{
		texture_->reload();
		if ( !objFile_.isModified() ) return;
		std::cout << "Reloading Mesh..." << std::endl;

		ObjData objData = objFile_.parseObj();
		reloadVertexData_( objData );
	}

	void Mesh::reloadVertexData_( const ObjData& obj )
	{
		initVertexData_( obj );
	}

	void Mesh::initVertexData_( const ObjData& obj )
	{
		std::vector<float> vertexData{};
		std::vector<unsigned int> indices{};

		std::vector<ivec3> uniqueVertices;
		std::map<ivec3, int, IVec3Comparator> uMap;

		for ( const auto& face : obj.faces ) {
			auto [ element, isUnique ] = uMap.try_emplace( face, uMap.size() );
			if ( isUnique ) {
				unsigned int vi = face.x - 1;
				unsigned int ui = face.y - 1;
				unsigned int ni = face.z - 1;
				const vec3& v 	= obj.vertices[ vi ];
				const vec2& u 	= obj.uvs[ ui ];
				const vec3& n	= obj.normals[ ni ];
				vertexData.insert( vertexData.end(), {
					v.x, v.y, v.z,	u.s, -u.t,	n.x, n.y, n.z
				} );

				indices.push_back( uMap.size() - 1 );
			}
			else {
				indices.push_back( element->second );
			}
		}
		//std::cout << "Polygons: " << indices.size() / 3 << std::endl;
		//std::cout << "Vertices: " << vertexData.size() / 8 << std::endl;
		indicesSize_ = indices.size();
		init_( vertexData, indices );
	}

    void Mesh::init_( std::vector<float> vertexData, std::vector<unsigned int> indices )
	{
	    unsigned int VBO;
	    glGenBuffers( 1, &VBO );
	    glBindBuffer( GL_ARRAY_BUFFER, VBO );
	    glBufferData( GL_ARRAY_BUFFER, vertexData.size() * sizeof( float ), vertexData.data(), GL_STATIC_DRAW );

	    glGenVertexArrays( 1, &VAO_ );
	    glBindVertexArray( VAO_ );

	    glGenBuffers( 1, &EBO_ );
	    glBindBuffer( GL_ELEMENT_ARRAY_BUFFER, EBO_ );
	    glBufferData( GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof( unsigned int ), indices.data(), GL_STATIC_DRAW );

	    glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof( float ), ( void* )( nullptr ) );
	    glEnableVertexAttribArray( 0 );

		glVertexAttribPointer( 1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof( float ), ( void* )( 3 * sizeof( float ) ) );
		glEnableVertexAttribArray( 1 );

		glVertexAttribPointer( 2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof( float ), ( void*)( 5 * sizeof( float ) ) );
		glEnableVertexAttribArray( 2 );
	}

    void Mesh::draw() const
	{
	    glUseProgram( shader->shaderProgram );
		glActiveTexture( GL_TEXTURE0 );
		glBindTexture( GL_TEXTURE_2D, texture_->texture );
        glBindVertexArray( VAO_ );

	    glDrawElements( GL_TRIANGLES, indicesSize_, GL_UNSIGNED_INT, nullptr );
		//glDrawArrays( GL_TRIANGLES, 0, vertexData_.size() / 5 );
	}
}
