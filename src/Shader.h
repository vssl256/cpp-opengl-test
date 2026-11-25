#pragma once

#include "Utils/File.h"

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
		void recompile();
		void setUniform1f( const char* name, float value );
		void setUniform1i( const char* name, int value );

        ~Shader();
        //Shader( const Shader& ) = delete;
        Shader& operator=( const Shader& ) = delete;
    };
}
