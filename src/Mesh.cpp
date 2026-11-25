#include "Mesh.h"
#include "Triangle.h"
#include "Shader.h"
#include "Texture.h"

#include <iostream>
#include <vector>
#include <glm/ext/vector_float3.hpp>

#include "glad/glad.h"

namespace Engine {
	Mesh::Mesh( std::vector<Triangle> triangles, Shader* shader, Texture* texture ) :
	triangles_( std::move( triangles ) ), shader_( shader ), texture_( texture ) {
		init_();
	}

	void Mesh::initIndices_() {
		for ( std::size_t i = 0; i < triangles_.size() * 3 - 1; i++ ) {
			indices_.insert( indices_.end(), { i, ++i, ++i } );
		}
	}

	void Mesh::initVertices_() {
		for ( auto t : triangles_ ) {
			vertices_.insert( vertices_.end(), {
				t.v1.x, t.v1.y, t.v1.z, 0.0f, 0.0f,
				t.v2.x, t.v2.y, t.v2.z, 1.0f, 0.0f,
				t.v3.x, t.v3.y, t.v3.z, 0.5f, 1.0f
			} );
		}
	}

    void Mesh::init_() {
		initIndices_();
		initVertices_();

	    unsigned int VBO;
	    glGenBuffers( 1, &VBO );
	    glBindBuffer( GL_ARRAY_BUFFER, VBO );
	    glBufferData( GL_ARRAY_BUFFER, vertices_.size() * sizeof( float ), vertices_.data(), GL_STATIC_DRAW );

	    glGenVertexArrays( 1, &VAO_ );
	    glBindVertexArray( VAO_ );

	    glGenBuffers( 1, &EBO_ );
	    glBindBuffer( GL_ELEMENT_ARRAY_BUFFER, EBO_ );
	    glBufferData( GL_ELEMENT_ARRAY_BUFFER, indices_.size() * sizeof( float ), indices_.data(), GL_STATIC_DRAW );

	    glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof( float ), ( void* )( nullptr ) );
	    glEnableVertexAttribArray( 0 );

		glVertexAttribPointer( 1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof( float ), ( void* )( 3 * sizeof( float ) ) );
		glEnableVertexAttribArray( 1 );
	}

    void Mesh::draw() const {
	    glUseProgram( shader_->shaderProgram );
		glActiveTexture( GL_TEXTURE0 );
		glBindTexture( GL_TEXTURE_2D, texture_->texture );
        glBindVertexArray( VAO_ );

	    glDrawElements( GL_TRIANGLES, triangles_.size() * 3, GL_UNSIGNED_INT, nullptr );
	}
}
