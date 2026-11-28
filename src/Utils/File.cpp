#include "File.h"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstring>
#include <cerrno>
#include <utility>
#include <vector>
#include <glm/glm.hpp>

namespace Utils {
    File::File( fs::path path, const char *name ) : path_( std::move( path ) ) {
        path_ += name;
		lastModified_ = fs::last_write_time( path_ );
    }

	ObjData File::parseObj() const {
		std::vector<vec3> vertices;
		std::vector<vec3> normals;
		std::vector<vec2> uvs;
		std::vector<ivec3> faces;

		std::istringstream input{ read() };
		std::vector<std::string> lines;
		for ( std::string line; std::getline( input, line ); ) {
			lines.push_back( line );
		}

		for ( const auto& line : lines ) {
			std::istringstream iss( line );

			std::string type;
			if ( !( iss >> type ) ) continue;

			if ( type == "v" ) {
				float a, b, c;
				iss >> a >> b >> c;
				vertices.push_back( vec3( a, b, c ) );
			}
			if ( type == "vn" ) {
				float a, b, c;
				iss >> a >> b >> c;
				normals.push_back( vec3( a, b, c ) );
			}
			if ( type == "vt" ) {
				float a, b;
				iss >> a >> b;
				uvs.push_back( vec2( a, b ) );
			}
			if ( type == "f" ) {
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
