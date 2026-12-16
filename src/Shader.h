#pragma once

#include "Utils/File.h"

#include <string>
#include <map>
#include <glm/glm.hpp>

using namespace glm;
namespace Engine {
    class Shader {
        const char* shaderPath_{ "assets/shaders/" };
		Utils::File vsFile_;
		Utils::File fsFile_;
        unsigned int vertexShader_{};
        unsigned int fragmentShader_{};
		int timeLocation_{};
		std::map<std::string, int> uniformLocations_;
        int init_();
        int link_();
		void initUniformLocations_();
        void deleteShaders_() const;
        static int compile_( unsigned int* shader, int type, const char* shaderSource );
        static int logShader_( const unsigned int* shader, int type );
        static int logProgram_( const unsigned int* program );
        static void logCompile_( int status );
    public:
        unsigned int shaderProgram{};
		Shader() = default;
        explicit Shader( const std::string& name );
		void use() const;
		void recompile();
		void setUniform( const char* uName, mat4 value );
		void setUniform( const char* uName, vec3 value );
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
