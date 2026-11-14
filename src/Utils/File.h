#pragma once

#include <string>
#include <filesystem>

namespace fs = std::filesystem;

namespace Utils {
    class File {
        fs::path path_;
		fs::file_time_type lastModified_;
    public:
		File() = default;
        File( fs::path path, const char *name );

        std::string read() const;
		bool isModified();
    };
}
