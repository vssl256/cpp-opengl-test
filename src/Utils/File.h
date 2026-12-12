#pragma once

#include <string>
#include <filesystem>
#include <vector>
#include <map>
#include <glm/glm.hpp>

namespace fs = std::filesystem;
using namespace glm;

struct ObjData {
	std::vector<vec3> vertices;
	std::vector<vec3> normals;
	std::vector<vec2> uvs;
	std::vector<ivec3> faces;
	bool isEmpty() {
		return !vertices.size();
	}
};

struct Common {
	//std::map<std::string, short> data;
	short lineHeight;
	short base;
	short scaleW;
	short scaleH;
	short pages;
	bool packed;
	short alphaChnl;
	short redChnl;
	short greenChnl;
	short blueChnl;
};

struct Kerning {
	//std::map<std::string, short> data;
	short first;
	short second;
	short amount;
};

struct Glyph {
	//std::map<std::string, short> data;
	short id;
	short x;
	short y;
	short width;
	short height;
	short xoffset;
	short yoffset;
	short xadvance;
	short page;
	short chnl;
};

struct FontData {
	Common common;
	std::vector<std::string> pages;
	std::vector<Glyph> chars;
	std::vector<Kerning> kernings;
	std::map<char, Glyph> charMap;
};

namespace Utils {
    class File {
		fs::file_time_type lastModified_;
    public:
		File() = default;
        File( fs::path path, const char *name );
		
        fs::path path_;
		ObjData parseObj() const;
		FontData parseFont() const;
		FontData parseFont2() const;
        std::string read() const;
		bool isModified();
    };
}
