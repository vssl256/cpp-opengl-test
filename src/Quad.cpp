#include "Quad.h"

#include <iostream>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float2.hpp>

#include "glad/glad.h"

namespace Engine {
	Quad::Quad( const float x, const float y, const float z, const float width, const float height, Shader* shader )
   	: shader_( shader ),
    pos_( x, y, z ),
    size_( width, height ) {
        init();
	}

    void Quad::init() {
	    const auto bl = glm::vec3{ pos_.x, pos_.y, pos_.z };
	    const auto br = glm::vec3{ pos_.x + size_.x, pos_.y, pos_.z };
	    const auto tr = glm::vec3{ pos_.x + size_.x, pos_.y + size_.y, pos_.z };
	    const auto tl = glm::vec3{ pos_.x, pos_.y + size_.y, pos_.z };
	    //const float vertices[] = {
	    //    tr.x, tr.y, tr.z,
	    //    br.x, br.y, br.z,
        //    bl.x, bl.y, bl.z,
	    //    tl.x, tl.y, tl.z
	    //};
		const float vertices[] = {
			 0.5f,  0.5f, 0.0f,  // top right
			 0.5f, -0.5f, 0.0f,  // bottom right
			-0.5f, -0.5f, 0.0f,  // bottom left
			-0.5f,  0.5f, 0.0f   // top left
		};
	    const unsigned int indices[] = {
	        0, 1, 3,
	        1, 2, 3
	    };

	    unsigned int VBO;
	    glGenBuffers( 1, &VBO );
	    glBindBuffer( GL_ARRAY_BUFFER, VBO );
	    glBufferData( GL_ARRAY_BUFFER, sizeof( vertices ), vertices, GL_STATIC_DRAW );

	    glGenVertexArrays( 1, &VAO_ );
	    glBindVertexArray( VAO_ );

	    glGenBuffers( 1, &EBO_ );
	    glBindBuffer( GL_ELEMENT_ARRAY_BUFFER, EBO_ );
	    glBufferData( GL_ELEMENT_ARRAY_BUFFER, sizeof( indices ), indices, GL_STATIC_DRAW );

	    glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof( float ), static_cast<void*>( nullptr ) );
	    glEnableVertexAttribArray( 0 );
	}

    void Quad::draw() const {
	    glUseProgram( shader_->shaderProgram );
        glBindVertexArray( VAO_ );
	    glBindBuffer( GL_ELEMENT_ARRAY_BUFFER, EBO_ );
	    glDrawElements( GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr );
	}
}

