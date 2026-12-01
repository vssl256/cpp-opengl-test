#include "Texture.h"
#include "stb_image.h"

#include <string>
#include <iostream>

#include "glad/glad.h"

namespace Engine {
	Texture::Texture( const std::string& name ) { 
		textureFile_ = Utils::File( texturePath_, ( name ).c_str() );
		switch ( loadTexture_() ) {
			case 0:
				std::cout << "Texture " << name << " loading SUCCESS\n";
				break;
			default:
				std::cerr << "Failed to load texture " << name << ": " << stbi_failure_reason() << '\n';
				break;
		}
	}

	void Texture::reload() {
		if ( !textureFile_.isModified() ) return;
		glDeleteTextures( 1, &texture );
		loadTexture_();
	}

	int Texture::loadTexture_() {
		int width{}, height{}, channels{};
		unsigned char* data = stbi_load( textureFile_.path_.string().data(), &width, &height, &channels, STBI_rgb_alpha );

		if ( data == nullptr ) return 1;

		if ( genTexture_( data, width, height ) == 0 ) {
			stbi_image_free( data );
			return 0;
		}

		return -1;
	}

	int Texture::genTexture_( unsigned char* data, int width, int height ) {
		glGenTextures( 1, &texture );
		glBindTexture( GL_TEXTURE_2D, texture );

		glTexParameteri(
			GL_TEXTURE_2D,
			GL_TEXTURE_MIN_FILTER,
			GL_NEAREST
		);
		glTexParameteri(
			GL_TEXTURE_2D,
			GL_TEXTURE_MAG_FILTER,
			GL_NEAREST            		
		);

		glTexImage2D(
			GL_TEXTURE_2D,
			0,
			GL_RGBA,
			width,
			height,
			0,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			data
		);

		glGenerateMipmap( GL_TEXTURE_2D );

		return 0;
	}
}
