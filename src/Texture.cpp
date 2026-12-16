#include "Texture.h"
#include "stb_image.h"

#include <string>
#include <iostream>

#include "glad/glad.h"

namespace Engine {
	Texture::Texture( const std::string& name )
	{ 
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

	void Texture::reload()
	{
		if ( !textureFile_.isModified() ) return;
		std::cout << "Reloading texture..." << std::endl;
		glDeleteTextures( 1, &texture );
		loadTexture_();
	}

	int Texture::loadTexture_()
	{
		int width{}, height{}, channels{};
		unsigned char* data = stbi_load( textureFile_.path_.string().data(), &width, &height, &channels, STBI_rgb_alpha );

		if ( data == nullptr ) {
			genMissingTexture_();
			std::cout << "Failed to load texture: " << stbi_failure_reason() << ". Generated dummy texture" << std::endl;
			return 1;
		}

		if ( genTexture_( data, width, height ) == 0 ) {
			stbi_image_free( data );
			return 0;
		}

		return -1;
	}

	int Texture::genTexture_( unsigned char* data, int width, int height )
	{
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

	void Texture::genMissingTexture_()
	{
		int size = 4;
		int cellSize = 1;

		unsigned char data[ size * size * 4 ];
		
		for ( int y = 0; y < size; y++ ) {
			for ( int x = 0; x < size; x++ ) {
				int step = ( y * size + x ) * 4;
				if ( ( x / cellSize + y / cellSize ) % 2 == 0 ) {
					data[ step + 0 ] = 255;
					data[ step + 1 ] = 0;
					data[ step + 2 ] = 255;
					data[ step + 3 ] = 255;
				}
				else {
					data[ step + 0 ] = 0; 
					data[ step + 1 ] = 0;
					data[ step + 2 ] = 0;
					data[ step + 3 ] = 255;
				}
			}
		}

		genTexture_( data, size, size );
	}
}
