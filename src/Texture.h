#pragma once

#include "Utils/File.h"

#include <string>

namespace Engine {
    class Texture {
        const char* texturePath_{ "assets/textures/" };
		Utils::File textureFile_;
		int loadTexture_();
		void genMissingTexture_();
		int genTexture_( unsigned char* data, int width, int height );
    public:
        Texture() = default;
		Texture( const std::string& name );
		void reload();
		unsigned int texture;
    };
}
