cmake_minimum_required(VERSION 3.20)

project(CppOpenGLTest LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(OpenMP REQUIRED)

add_library(glad STATIC
        third_party/glad/src/glad.c
)

target_include_directories(glad PUBLIC
        third_party/glad/include
)

#add_executable(Test tests/main.cpp
#        tests/window.cpp
#        tests/window.h
#        tests/Render.cpp
#        tests/Render.h)

add_executable(CppOpenGLTest src/main.cpp
        src/Window.cpp
        src/Window.h
        src/Shader.cpp
        src/Shader.h
        src/Quad.cpp
        src/Quad.h
        src/Texture.cpp
        src/Texture.h
		src/Triangle.cpp
		src/Triangle.h
		src/Mesh.cpp
		src/Mesh.h
		src/Object.cpp
		src/Object.h
		src/Renderer.cpp
		src/Renderer.h
		src/Camera.cpp
		src/Camera.h
		src/Font.cpp
		src/Font.h
		src/Physics.cpp
		src/Physics.h
		src/Player.cpp
		src/Player.h
		src/Scene.cpp
		src/Scene.h

		src/Utils/File.cpp
		src/Utils/File.h
		src/Utils/Timer.cpp
		src/Utils/Timer.h
		
		src/debug.h

		src/stb.cpp
)

target_link_libraries(CppOpenGLTest PRIVATE
        glad
        glfw
        glm::glm
		OpenMP::OpenMP_CXX
)
