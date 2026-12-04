#pragma once

#include "Utils/File.h"

#include <string>

namespace Engine {
	class Font {
        const char* fontPath_{ "assets/fonts/" };
		Utils::File fontFile_;
		FontData fontData_;

	public:
		Font( const std::string& name );
		Glyph getChar( char c );
		void reload();
	};
}
