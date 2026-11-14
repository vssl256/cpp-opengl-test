#include "File.h"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstring>
#include <cerrno>
#include <utility>

namespace Utils {
    File::File( fs::path path, const char *name ) : path_( std::move( path ) ) {
        path_ += name;
		lastModified_ = fs::last_write_time( path_ );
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
