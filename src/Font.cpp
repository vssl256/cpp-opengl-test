#include "Font.h"
#include "Texture.h"
#include "Shader.h"

#include <iostream>
#include <string>

namespace Engine {
	Font::Font( const std::string& name, Shader* shader, Texture* texture, float size ) :
	shader( shader ), texture( texture ), size( size )
	{
		fontFile_ = Utils::File( fontPath_, ( name + ".json" ).c_str() ) ;
		fontData_ = fontFile_.parseFont();
	}

	short Font::getAtlasWidth()
	{
		return fontData_.common.scaleW;
	}

	short Font::getAtlasHeight()
	{
		return fontData_.common.scaleH;
	}

	Glyph Font::getChar( char c )
	{
		return fontData_.charMap[ c ];
	}

	void Font::reload()
	{
		if ( !fontFile_.isModified() ) return;
		fontData_ = fontFile_.parseFont();
	}
}
