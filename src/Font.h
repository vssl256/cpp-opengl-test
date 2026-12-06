#pragma once

#include "Utils/File.h"
#include "Texture.h"
#include "Shader.h"

#include <string>

namespace Engine {
	class Font {
        const char* fontPath_{ "assets/fonts/" };
		Utils::File fontFile_;
		FontData fontData_;

	public:
		Font( const std::string& name, Shader* shader, Texture* texture, float size );
		Glyph getChar( char c );
		short getAtlasWidth();
		short getAtlasHeight();
		void reload();
		Shader* shader;
		Texture* texture;
		float size{ 1.0f };
	};
}
