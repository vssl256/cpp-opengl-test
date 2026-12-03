#include "Font.h"

#include <string>

namespace Engine {
	Font::Font( const std::string& name ) {
		fontFile_ = Utils::File( fontPath_, ( name + ".json" ).c_str() ) ;
		fontData_ = fontFile_.parseFont();
	}
}
