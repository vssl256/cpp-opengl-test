#include "Mesh.h"
#include "Triangle.h"
#include "Shader.h"
#include "Texture.h"

#include <iostream>
#include <vector>
#include <algorithm>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_uint3.hpp>

#include "glad/glad.h"

namespace Engine {
	Mesh::Mesh( std::vector<Triangle> triangles, Shader* shader, Texture* texture ) :
	triangles_( std::move( triangles ) ), shader_( shader ), texture_( texture )
	{
		initTriangles_();
	}

	Mesh::Mesh( std::vector<vec3> vertices, std::vector<vec2> uvs, std::vector<uvec3> faces, Shader* shader, Texture* texture ) :
	faces_( std::move( faces ) ), shader_( shader ), texture_( texture ) 
	{
		initVertexData_( std::move( vertices ), std::move( uvs ) );
		init_();
	}

	bool Mesh::contains_( std::vector<uvec3> arr, uvec3 v ) {
		for ( uvec3 v1 : arr ) {
			if ( v1 == v ) return true;
		}
		return false;
	}

	int Mesh::getIndex_( std::vector<uvec3> arr, uvec3 v ) {
		for ( int i = 0; i < arr.size(); i++ ) {
			if ( arr[ i ] == v ) return i;
		}
		return -1;
	}
	
	void Mesh::initVertexData_( std::vector<vec3> vertices, std::vector<vec2> uvs )
	{
		//for ( std::size_t i = 0; i < vertices.size(); i++ ) {
		//	vec3 v = vertices[ i ];
		//	vec2 u = uvs[ i ];
		//	vertexData_.insert( vertexData_.end(), {
		//		v.x, v.y, v.z,	u.s, u.t
		//	} );
		//}
		//std::vector<uvec3> objIndices;
		//short i{};
		//for ( auto face : faces_ ) {
		//	if ( !contains_( objIndices, face ) ) {
		//		objIndices.push_back( face );
		//		indices_.push_back( i );
		//		i++;
		//	}
		//	else {
		//		indices_.push_back( i );
		//		i++;
		//	}
		//}
		//indices_ = { 1,3,0,3,2,0 };
		std::vector<uvec3> uniqueFaces;
		for ( auto face : faces_ ) {
			int index = getIndex_( uniqueFaces, face );
			if ( index == -1 ) {
				unsigned int vi = face.x - 1;
				unsigned int ui = face.y - 1;
				vec3& v 		= vertices[ vi ];
				vec2& u 		= uvs[ ui ];
				vertexData_.insert( vertexData_.end(), {
						v.x, v.y, v.z,	u.s, u.t
				} );

				uniqueFaces.push_back( face );
				indices_.push_back( uniqueFaces.size() - 1 );
			}
			else {
				indices_.push_back( index );
			}
		}
		std::cout << "Indices: ";
		for ( auto i : indices_ ) {
			std::cout << i << ' ';
		}
		std::cout << "\nSize: " << indices_.size() << std::endl;
	}

	void Mesh::initIndices_()
	{
		for ( unsigned int i = 0; i < triangles_.size() * 3 - 1; i++ ) {
			indices_.insert( indices_.end(), { i, ++i, ++i } );
		}
	}

	void Mesh::initVertices_()
	{
		for ( auto t : triangles_ ) {
			vertexData_.insert( vertexData_.end(), {
				t.v1.x, t.v1.y, t.v1.z, t.u1.x, t.u1.y,
				t.v2.x, t.v2.y, t.v2.z, t.u2.x, t.u2.y,
				t.v3.x, t.v3.y, t.v3.z, t.u3.x, t.u3.y
			} );
		}
	}

	void Mesh::initTriangles_()
	{
		initIndices_();
		initVertices_();
		init_();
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
	    glUseProgram( shader_->shaderProgram );
		glActiveTexture( GL_TEXTURE0 );
		glBindTexture( GL_TEXTURE_2D, texture_->texture );
        glBindVertexArray( VAO_ );

	    glDrawElements( GL_TRIANGLES, faces_.size(), GL_UNSIGNED_INT, nullptr );
		//glDrawArrays( GL_TRIANGLES, 0, vertexData_.size() / 5 );
	}
}
