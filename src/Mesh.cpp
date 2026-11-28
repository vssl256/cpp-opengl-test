#include "Mesh.h"
#include "Triangle.h"
#include "Shader.h"
#include "Texture.h"
#include "Utils/File.h"

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <glm/glm.hpp>

#include "glad/glad.h"

namespace Engine {
	Mesh::Mesh( std::vector<vec3> vertices, std::vector<vec2> uvs, std::vector<ivec3> faces, Shader* shader, Texture* texture ) :
	faces_( std::move( faces ) ), shader( shader ), texture_( texture ) 
	{
		initVertexData_( std::move( vertices ), std::move( uvs ) );
		init_();
	}

	Mesh::Mesh( const std::string& name, Shader* shader, Texture* texture ) :
   	shader( shader ), texture_( texture )
	{
		meshObj = Utils::File( modelPath_, ( name + ".obj" ).c_str() );
		ObjData objData = meshObj.parseObj();
		faces_ = objData.faces;
		initVertexData_( objData.vertices, objData.uvs );
		init_();
	}

	void Mesh::reload() {
		if ( !meshObj.isModified() ) return;
		std::cout << "Reloading Mesh..." << std::endl;

		ObjData objData = meshObj.parseObj();
		faces_ = objData.faces;
		reloadVertexData_( objData.vertices, objData.uvs );
		init_();
	}

	unsigned int Mesh::getIndex_( std::vector<ivec3> arr, ivec3 v ) {
		for ( int i = 0; i < arr.size(); i++ ) {
			if ( arr[ i ] == v ) return i;
		}
		return -1;
	}

	void Mesh::reloadVertexData_( std::vector<vec3> vertices, std::vector<vec2> uvs ) {
		vertexData_.clear();
		indices_.clear();
		initVertexData_( vertices, uvs );
	}
	
	void Mesh::initVertexData_( std::vector<vec3> vertices, std::vector<vec2> uvs )
	{
		std::vector<ivec3> uniqueVertices;
		int i = 0;
		for ( const auto& face : faces_ ) {
			int index = getIndex_( uniqueVertices, face );
			if ( index == -1 ) {
				i++;
				unsigned int vi = face.x - 1;
				unsigned int ui = face.y - 1;
				const vec3& v 	= vertices[ vi ];
				const vec2& u 	= uvs[ ui ];
				vertexData_.insert( vertexData_.end(), {
						v.x, v.y, v.z,	u.s, -u.t
				} );

				uniqueVertices.push_back( face );
				indices_.push_back( uniqueVertices.size() - 1 );
			}
			else {
				indices_.push_back( index );
			}
		}
		std::cout << "Size: " << indices_.size() << std::endl;
		std::cout << "Vertices: " << vertexData_.size() / 5 << std::endl;
		std::cout << i << std::endl;
	}

    void Mesh::init_()
	{
	    unsigned int VBO;
	    glGenBuffers( 1, &VBO );
	    glBindBuffer( GL_ARRAY_BUFFER, VBO );
	    glBufferData( GL_ARRAY_BUFFER, vertexData_.size() * sizeof( float ), vertexData_.data(), GL_STATIC_DRAW );

	    glGenVertexArrays( 1, &VAO_ );
	    glBindVertexArray( VAO_ );

	    glGenBuffers( 1, &EBO_ );
	    glBindBuffer( GL_ELEMENT_ARRAY_BUFFER, EBO_ );
	    glBufferData( GL_ELEMENT_ARRAY_BUFFER, indices_.size() * sizeof( unsigned int ), indices_.data(), GL_STATIC_DRAW );

	    glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof( float ), ( void* )( nullptr ) );
	    glEnableVertexAttribArray( 0 );

		glVertexAttribPointer( 1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof( float ), ( void* )( 3 * sizeof( float ) ) );
		glEnableVertexAttribArray( 1 );
	}

    void Mesh::draw() const
	{
	    glUseProgram( shader->shaderProgram );
		glActiveTexture( GL_TEXTURE0 );
		glBindTexture( GL_TEXTURE_2D, texture_->texture );
        glBindVertexArray( VAO_ );

	    glDrawElements( GL_TRIANGLES, faces_.size(), GL_UNSIGNED_INT, nullptr );
		//glDrawArrays( GL_TRIANGLES, 0, vertexData_.size() / 5 );
	}
}
