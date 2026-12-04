#include "Font.h"

#include <iostream>
#include <string>

namespace Engine {
	Font::Font( const std::string& name )
	{
		fontFile_ = Utils::File( fontPath_, ( name + ".json" ).c_str() ) ;
		fontData_ = fontFile_.parseFont();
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
