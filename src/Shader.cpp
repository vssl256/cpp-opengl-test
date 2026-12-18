#include "Shader.h"
#include "Utils/File.h"

#include <iostream>
#include <ostream>
#include <map>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "glad/glad.h"

namespace Engine {
    Shader::Shader( const std::string& name ) {
		vsFile_ = Utils::File( shaderPath_, ( name + ".vert" ).c_str() );
		fsFile_ = Utils::File( shaderPath_, ( name + ".frag" ).c_str() );
        logCompile_( init_() );
    }

    Shader::~Shader() {
        glDeleteProgram( shaderProgram );
    }

    int Shader::init_()
	{
        const int vsStatus = compile_( &vertexShader_, GL_VERTEX_SHADER, vsFile_.read().c_str() );
        const int fsStatus = compile_( &fragmentShader_, GL_FRAGMENT_SHADER, fsFile_.read().c_str() );
        if ( vsStatus + fsStatus != 0 ) {
            deleteShaders_();
            return 1;
        }
        if ( link_() != 0 ) return -1;

        glUseProgram( shaderProgram );
		initUniformLocations_();
        return 0;
    }

	void Shader::initUniformLocations_()
	{
		uniformLocations_.insert_or_assign( "mvp", getUniformLocation( "mvp" ) );
		uniformLocations_.insert_or_assign( "model", getUniformLocation( "model" ) );
		uniformLocations_.insert_or_assign( "viewPos", getUniformLocation( "viewPos" ) );
		uniformLocations_.insert_or_assign( "color", getUniformLocation( "color" ) );
	}

	void Shader::setUniform( const char* uName, mat4 value )
	{
		setUniformMatrix4fv( uniformLocations_[ uName ], value );
	}

	void Shader::setUniform( const char* uName, vec3 value )
	{
		setUniform3fv( uniformLocations_[ uName ], value );
	}

	void Shader::setUniformMatrix4fv( int loc, mat4 value )
	{
		glUniformMatrix4fv( loc, 1, GL_FALSE, value_ptr( value ) );
	}

	void Shader::setUniform3fv( int loc, vec3 value )
	{
		glUniform3fv( loc, 1, value_ptr( value ) );
	}

	void Shader::setUniform1i( const char* name, int value )
	{
		glUniform1i( glGetUniformLocation( shaderProgram, name ), value );
	}

	void Shader::setUniform1f( int loc, float value )
	{
		glUniform1f( loc, value );
	}

	int Shader::getUniformLocation( const char* name )
	{
		return glGetUniformLocation( shaderProgram, name );
	}

	void Shader::use() const
	{
		glUseProgram( shaderProgram );
	}

	void Shader::recompile()
	{
		if ( !vsFile_.isModified() && !fsFile_.isModified() )	return;
	  	std::cout << "\nRecompiling...\n";

		const int vsStatus = compile_( &vertexShader_, GL_VERTEX_SHADER, vsFile_.read().c_str() );
		const int fsStatus = compile_( &fragmentShader_, GL_FRAGMENT_SHADER, fsFile_.read().c_str() );

		if ( vsStatus + fsStatus != 0 ) {
            deleteShaders_();
			logCompile_( 1 );
            return;
	    }
	    if ( link_() != 0 ) {
			logCompile_( -1 );
			return;
		}
	                                      
	    glUseProgram( shaderProgram );
		initUniformLocations_();
		logCompile_( 0 );
	    return; 
	}

    int Shader::link_()
	{
        shaderProgram = glCreateProgram();
        glAttachShader( shaderProgram, vertexShader_ );
        glAttachShader( shaderProgram, fragmentShader_ );
        glLinkProgram( shaderProgram );

        deleteShaders_();

        if ( logProgram_( &shaderProgram ) != 0 ) return -1;
        return 0;
    }

    void Shader::deleteShaders_() const
	{
        glDetachShader( shaderProgram, vertexShader_ );
        glDetachShader( shaderProgram, fragmentShader_ );
        glDeleteShader( vertexShader_ );
        glDeleteShader( fragmentShader_ );
    }

    int Shader::compile_( unsigned int *shader, const int type, const char *shaderSource )
	{
        *shader = glCreateShader( type );

        glShaderSource( *shader, 1, &shaderSource, nullptr );
        glCompileShader( *shader );

        return logShader_( shader, type );
    }

    void Shader::logCompile_( const int status )
	{
        switch ( status ) {
            case 0: std::clog << "Program linkage SUCCESS\n"; break;
            case 1: std::cerr << "Shader compilation FAILED" << std::endl; break;
            case -1: std::cerr << "Program linkage FAILED" << std::endl; break;
            default: std::cerr << "Something is really fucked" << std::endl; break;
        }
    }

    int Shader::logShader_( const unsigned int *shader, const int type )
	{
        int success;

        glGetShaderiv( *shader, GL_COMPILE_STATUS, &success );
        if ( success ) return 0;

        char infoLog[512];
        glGetShaderInfoLog( *shader, 512, nullptr, infoLog );
        const std::string_view shaderType{ type == GL_VERTEX_SHADER ? "Vertex" : "Fragment" };
        std::cerr << shaderType << " shader compilation failed: " << infoLog << std::endl;

        return 1;
    }

    int Shader::logProgram_( const unsigned int *program )
	{
        int success;

        glGetProgramiv( *program, GL_LINK_STATUS, &success );
        if ( success ) return 0;

        char infoLog[512];
        glGetProgramInfoLog( *program, 512, nullptr, infoLog );
        std::cerr << "Program linking failed: " << infoLog << std::endl;
        return 1;
    }
}
