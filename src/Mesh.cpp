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

	float remap( float x, float x1, float x2, float y1, float y2 )
	{
		return y1 + ( ( x - x1 ) * ( y2 - y1 ) ) / ( x2 - x1 );
	}	

	Mesh::Mesh( Font* font, const std::string& text ) 
	{
		texture_ = font->texture;
		shader = font->shader;
		std::vector<Quad> quads;
		std::size_t x{};
		std::size_t y{};
		short aWidth = font->getAtlasWidth();
		short aHeight = font->getAtlasHeight();
		for ( const auto& c : text ) {
			Quad quad;
			Glyph glyph = font->getChar( c );

			float xMin = ( float )x / 960 * 2.0f - 1.0f;
			float xMax = ( float )( x + glyph.width ) / 960 * 2.0f - 1.0f;
			float yMin = 0.0f - ( float )y / 540;
			float yMax = 1.0f - ( float )( y + glyph.height ) / 540 * 2.0f;


			float sMin = ( float )glyph.x / aWidth;
			float sMax = ( float )( glyph.x + glyph.width ) / aWidth;
			float tMin = ( float ) glyph.y / aHeight;
			float tMax = ( float )( glyph.y + glyph.height ) / aHeight;
			//xMin = -1.0f;
			//xMax = 1.0f;
			//yMin = -1.0f;
			//yMax = 1.0f;
			//sMin = 0.0f;
			//sMax = 1.0f;
			//tMin = 0.0f;
			//tMax = 1.0f;

			quad.vertices[ 0 ] = vec2( xMin, yMin );
			quad.vertices[ 1 ] = vec2( xMax, yMin );
			quad.vertices[ 2 ] = vec2( xMin, yMax );
			quad.vertices[ 3 ] = vec2( xMax, yMax );
			x += glyph.width + glyph.xadvance;

			quad.uvs[ 0 ] = vec2( sMin, tMin );
			quad.uvs[ 1 ] = vec2( sMax, tMin );
			quad.uvs[ 2 ] = vec2( sMin, sMax );
			quad.uvs[ 3 ] = vec2( sMax, sMax );

			quads.push_back( quad );
		}
		initTextVertexData_( quads );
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

	void Mesh::initTextVertexData_( const std::vector<Quad>& quads )
	{
		std::vector<float> vertexData{};
		std::vector<unsigned int> indices{};

		unsigned int index{};
		for ( const auto& q : quads ) {
			for ( std::size_t i{}; i < 4; i++ ) {
				const vec2& v = q.vertices	[ i ];
				const vec2& u = q.uvs		[ i ];
				vertexData.insert( vertexData.end(), {
					v.x, v.y,	u.s, u.t
				} );
			}
			indices.insert( indices.end(), {
				index, index+1, index+2,
				index+2, index+1, index+3
			} );
			index+=4;
		}
		indicesSize_ = indices.size();
		initText_( vertexData, indices );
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

	void Mesh::initText_( const std::vector<float>& vertexData, const std::vector<unsigned int>& indices )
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
		
		glVertexAttribPointer( 0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof( float ), ( void* )( nullptr ) );
		glEnableVertexAttribArray( 0 );

		glVertexAttribPointer( 1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof( float ), ( void* )( 2 * sizeof( float ) ) );
		glEnableVertexAttribArray( 1 );
	}

    void Mesh::init_( const std::vector<float>& vertexData, const std::vector<unsigned int>& indices )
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
