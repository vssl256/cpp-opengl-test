#include "File.h"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstring>
#include <cstdio>
#include <cerrno>
#include <utility>
#include <vector>
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>

namespace Utils {
    File::File( fs::path path, const char *name ) : path_( std::move( path ) ) {
        path_ += name;
		std::error_code err{};
		lastModified_ = fs::last_write_time( path_, err );
    }

	FontData File::parseFont() const // if parseFont is that good, why there isn't parseFont2? oh, wait
	{
		Common common{};
		std::vector<std::string> pages;
		std::vector<Glyph> chars;
		Glyph glyph{};
		std::vector<Kerning> kernings;
		Kerning kerning{};
		std::map<char, Glyph> charMap;

		std::istringstream input{ read() };
		for ( std::string line; std::getline( input, line ); ) {
			std::istringstream iss( line );

			std::string type;
			if ( !( iss >> type ) ) continue;

			if ( type == "char" ) {
				std::sscanf( line.c_str(),
					"%*s id=%i x=%i y=%i width=%i height=%i xoffset=%i yoffset=%i xadvance=%i page=%i chnl=%i",
					&glyph.id,
					&glyph.x, &glyph.y,
					&glyph.width, &glyph.height,
					&glyph.xoffset, &glyph.yoffset,
					&glyph.xadvance,
					&glyph.page, &glyph.chnl
				);
				chars.push_back( glyph );
				charMap.insert( { ( char )glyph.id, glyph } );
				glyph = {};
				continue;
			}

			if ( type == "common" ) {
				std::sscanf( line.c_str(),
					"%*s lineHeight=%i base=%i scaleW=%i scaleH=%i pages=%i packed=%i alphaChnl=%i redChnl=%i greenChnl=%i blueChnl=%i",
					&common.lineHeight,
					&common.base,
					&common.scaleW, &common.scaleH,
					&common.pages, &common.packed,
					&common.alphaChnl, &common.redChnl, &common.greenChnl, &common.blueChnl
				);
			}

			if ( type == "page" ) {
				char page[16];
				std::sscanf( line.c_str(),
					"%*s %*s file=\"%16[^\"]\"",
					&page
				);
				pages.push_back( page );
			}

		}
		return FontData{ common, pages, chars, kernings, charMap };
	}

	FontData File::parseFont2() const
	{
		Common common{};
		std::vector<std::string> pages;
		std::vector<Glyph> chars;
		Glyph glyph{};
		std::vector<Kerning> kernings;
		Kerning kerning{};
		std::map<char, Glyph> charMap;

		std::istringstream input{ read() };
		std::string state{ "search" };
		for ( std::string line; std::getline( input, line ); ) {
			std::istringstream iss( line );

			std::string type;
			if ( !( iss >> type ) ) continue;

			if ( state == "chars" ) {
				if ( type == "}," || type == "}" ) {
					chars.push_back( glyph );
					charMap.insert( { ( char )glyph.id, glyph } );
					glyph = {};
					continue;
				}
				else if ( type == "\"id\":" ) iss >> glyph.id;
				else if ( type == "\"x\":" ) iss >> glyph.x;
				else if ( type == "\"y\":" ) iss >> glyph.y;
				else if ( type == "\"width\":" ) iss >> glyph.width;
				else if ( type == "\"height\":" ) iss >> glyph.height;
				else if ( type == "\"xoffset\":" ) iss >> glyph.xoffset;
				else if ( type == "\"yoffset\":" ) iss >> glyph.yoffset;
				else if ( type == "\"xadvance\":" ) iss >> glyph.xadvance;
				else if ( type == "\"page\":" ) iss >> glyph.page;
				else if ( type == "\"chnl\":" ) iss >> glyph.chnl;

				else if ( type == "]," || type == "]" ) state = "search";
				else continue;
			}
			else if ( state == "kernings" ) {
				if ( type == "}," || type == "}" ) {
					kernings.push_back( kerning );
					kerning = {};
					continue;
				}
				else if ( type == "\"first\":" ) iss >> kerning.first;
				else if ( type == "\"second\":" ) iss >> kerning.second;
				else if ( type == "\"amount\":" ) iss >> kerning.amount;

				else if ( type == "]," || type == "]" ) state = "search";
				else continue;
			}
			else if ( state == "common" ) {
				if ( type == "\"lineHeight\":" ) iss >> common.lineHeight;
				else if ( type == "\"base\":" ) iss >> common.base;
				else if ( type == "\"scaleW\":" ) iss >> common.scaleW;
				else if ( type == "\"scaleH\":" ) iss >> common.scaleH;
				else if ( type == "\"pages\":" ) iss >> common.pages;
				else if ( type == "\"packed\":" ) iss >> common.packed;
				else if ( type == "\"alphaChnl\":" ) iss >> common.alphaChnl;
				else if ( type == "\"redChnl\":" ) iss >> common.redChnl;
				else if ( type == "\"greenChnl\":" ) iss >> common.greenChnl;
				else if ( type == "\"blueChnl\":" ) iss >> common.blueChnl;
				else if ( type == "}," || type == "}" ) state = "search";
			}
			else if ( state == "pages" ) {
				if ( type != "]," && type != "]" )
					pages.push_back( type );
				else
					state = "search";
			}

			if ( state != "search" ) continue;

			if ( type == "\"common\":" ) state = "common";
			else if ( type == "\"pages\":" ) state = "pages";
			else if ( type == "\"chars\":" ) state = "chars";
			else if ( type == "\"kernings\":" ) state = "kernings";
		}
		return FontData{ common, pages, chars, kernings, charMap };
	}

	ObjData File::parseObj() const {
		std::vector<vec3> vertices;
		std::vector<vec3> normals;
		std::vector<vec2> uvs;
		std::vector<ivec3> faces;

		std::istringstream input{ read() };

		for ( std::string line; std::getline( input, line ); ) {
			std::istringstream iss( line );

			std::string type;
			if ( !( iss >> type ) ) continue;

			if ( type == "v" ) {
				float a, b, c;
				iss >> a >> b >> c;
				vertices.push_back( vec3( a, b, c ) );
			}
			else if ( type == "vn" ) {
				float a, b, c;
				iss >> a >> b >> c;
				normals.push_back( vec3( a, b, c ) );
			}
			else if ( type == "vt" ) {
				float a, b;
				iss >> a >> b;
				uvs.push_back( vec2( a, b ) );
			}
			else if ( type == "f" ) {
				int a, b, c;
				char del;
				iss >> a >> del >> b >> del >> c;
				faces.push_back( ivec3( a, b, c ) );
				iss >> a >> del >> b >> del >> c;
				faces.push_back( ivec3( a, b, c ) );
				iss >> a >> del >> b >> del >> c;
				faces.push_back( ivec3( a, b, c ) );
			}
		}

		return ObjData{ vertices, normals, uvs, faces };
	}

	std::string File::read() const {
        std::ifstream file( path_.c_str(), std::ios::binary );
        if ( !file.is_open() ) {
            std::cerr << "Could not open " << path_ << " " << strerror( errno ) << " " << path_ << std::endl;
            return "";
        }

        const std::size_t size = fs::file_size( path_ );

        std::string buffer;
        buffer.resize( size );
        file.read( buffer.data(), size );
        file.close();

        return std::move( buffer );
    }

	bool File::isModified() {
		std::error_code err{};
		bool isModified = fs::last_write_time( path_.c_str(), err ) != lastModified_;
		lastModified_ = fs::last_write_time( path_.c_str(), err );
		return isModified;
	}
}
