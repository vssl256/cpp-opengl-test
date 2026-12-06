#pragma once

#include "Utils/File.h"

#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
    class Shader {
        const char* shaderPath_{ "assets/shaders/" };
		Utils::File vsFile;
		Utils::File fsFile;
        unsigned int vertexShader_{};
        unsigned int fragmentShader_{};
		int timeLocation_{};
        int init();
        int link();
        void deleteShaders() const;
        static int compile( unsigned int* shader, int type, const char* shaderSource );
        static int logShader( const unsigned int* shader, int type );
        static int logProgram( const unsigned int* program );
        static void logCompile( int status );
    public:
        unsigned int shaderProgram{};
		Shader() = default;
        explicit Shader( const std::string& name );
		void use() const;
		void recompile();
		int getUniformLocation( const char* name );
		void setUniform1f( int loc, float value );
		void setUniform1i( const char* name, int value );
		void setUniformMatrix4fv( int loc, mat4 value );
		void setUniform3fv( int loc, vec3 value );

        ~Shader();
        //Shader( const Shader& ) = delete;
        Shader& operator=( const Shader& ) = delete;
    };
}
