#pragma once

#include <string>

namespace Engine {
    class Texture {
        const char* texturePath_{ "assets/textures/" };
		int loadTexture_( const char* name );
		int genTexture_( unsigned char* data, int width, int height );
    public:
        Texture() = default;
		Texture( const std::string& name );
		unsigned int texture;
    };
}
