#include "File.h"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstring>
#include <cerrno>
#include <utility>
#include <vector>
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>

namespace Utils {
    File::File( fs::path path, const char *name ) : path_( std::move( path ) ) {
        path_ += name;
		lastModified_ = fs::last_write_time( path_ );
    }

	FontData File::parseFont() const {
		double start = glfwGetTime();

		Common common{};
		std::vector<std::string> pages;
		std::vector<Glyph> chars;
		Glyph glyph{};
		std::vector<Kerning> kernings;
		Kerning kerning{};

		std::istringstream input{ read() };
		std::string state{ "search" };
		for ( std::string line; std::getline( input, line ); ) {
			std::istringstream iss( line );

			std::string type;
			if ( !( iss >> type ) ) continue;

			if ( state == "chars" ) {
				if ( type == "}," || type == "}" ) {
					chars.push_back( glyph );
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

		std::cout << chars.size() << ' ' << kernings.size() << ' ' << pages[ 0 ] << std::endl;

		std::cout << ( glfwGetTime() - start ) * 1000 << " ms" << std::endl;

		return FontData{ common, pages, chars, kernings };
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
		bool isModified = fs::last_write_time( path_.c_str() ) != lastModified_;
		lastModified_ = fs::last_write_time( path_.c_str() );
		return isModified;
	}
}
