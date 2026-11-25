#include "Window.h"
#include "Shader.h"
#include "Quad.h"
#include "Texture.h"
#include "Triangle.h"
#include "Mesh.h"
//#include "Wav.h"
#include "miniaudio.h"
#include <iostream>
#include <cmath>
#include <vector>

#include <glm/ext/vector_float3.hpp>
#include <GLFW/glfw3.h>

using namespace Engine;
using glm::vec3;
int main() 
{
    {
        Window window{ "C++ GLFW Window", 640, 480 };
		Texture texture{ "a.png" };
		//Texture texture2{ "b.png" };

		//Wav audio{};
        Shader shader{ "a" };
		//std::vector<Quad> quads;
		//Quad quad{ -1.0f, -1.0f, 0.0f, 1.0f, 2.0f, &shader, &texture };
		//Quad quad2{ 0.0f, -1.0f, 0.0f, 1.0f, 2.0f, &shader, &texture2 };
		//
		//std::size_t height = 1;
		//std::size_t width = 1;
		//for ( float y = -1.0f; y < 1.0f; y += 2.0f / height ) {
		//	for ( float x = -1.0f; x < 1.0f; x += 2.0f / width ) {
		//		Quad qud{ x, y, 0.0f, 2.0f / width, 2.0f / height, &shader, &texture };
		//		quads.push_back( qud );	
		//	}   	
        //}

		std::vector<Triangle> triangles;
		Triangle t1{ vec3( -1.0f, -1.0f, 0.0f ), vec3( 1.0f, 1.0f, 0.0f ), vec3( -1.0f, 1.0f, 0.0f ) };
		Triangle t2{ vec3( 1.0f, 1.0f, 0.0f ), vec3( 1.0f, -1.0f, 0.0f ), vec3( -1.0f, -1.0f, 0.0f ) };
		triangles.insert( triangles.end(), { t1, t2 } );
		Mesh mesh{ triangles, &shader, &texture };

		double currentTime = glfwGetTime();
		double deltaTime{};
		double timeElapsed{};
		int fps{};

		//ma_result result;
		//ma_engine engine;

		//ma_sound sound;
		//result = ma_engine_init( NULL, &engine );
		//result = ma_sound_init_from_file( &engine, "patient.wav", 0, NULL, NULL, &sound );
		//ma_sound_seek_to_pcm_frame( &sound, 6666666 );
		//ma_sound_start( &sound );
		//ma_uint64 curFrame;
		//float current{};

        while ( !window.shouldClose() ) {
			//ma_sound_get_cursor_in_pcm_frames( &sound, &curFrame );
			//float target = audio.getSample( curFrame );
			//shader.setUniform1f( "time", target );
			if ( window.isKeyPressed( GLFW_KEY_L ) ) {
				std::cout << '\a' << std::flush;
			}
            Window::clear();
			
			//for ( auto qd : quads ) {
			//	qd.draw();
			//}
            //quad.draw();
			//quad2.draw();
			mesh.draw();

            window.swapBuffers();
            Window::pollEvents();
			if ( timeElapsed > 1.0 ) {
				fps = 1 / ( glfwGetTime() - currentTime );
				window.rename( fps );
				timeElapsed = 0;
			}
            shader.recompile();
			deltaTime = glfwGetTime() - currentTime;
			timeElapsed += deltaTime;
			currentTime = glfwGetTime();
        }
		//ma_sound_stop( &sound );
    }

    glfwTerminate();

    return 0;
}
