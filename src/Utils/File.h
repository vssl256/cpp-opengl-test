#pragma once

#include <string>
#include <filesystem>
#include <map>
#include <vector>
#include <glm/glm.hpp>

namespace fs = std::filesystem;
using namespace glm;

struct ObjData {
	std::vector<vec3> vertices;
	std::vector<vec3> normals;
	std::vector<vec2> uvs;
	std::vector<ivec3> faces;
};

namespace Utils {
    class File {
        fs::path path_;
		fs::file_time_type lastModified_;
    public:
		File() = default;
        File( fs::path path, const char *name );
		
		ObjData parseObj() const;
        std::string read() const;
		bool isModified();
    };
}
