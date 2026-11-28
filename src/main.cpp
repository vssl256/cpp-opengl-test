#include "Window.h"
#include "Shader.h"
#include "Quad.h"
#include "Texture.h"
#include "Triangle.h"
#include "Mesh.h"
#include "Object.h"
#include "Renderer.h"
#include "Camera.h"

#include <iostream>
#include <cmath>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>

#define WIN_WIDTH 960
#define WIN_HEIGHT 540

using namespace Engine;
using namespace glm;
int main() 
{
    {
        Window window{ "C++ GLFW Window", WIN_WIDTH, WIN_HEIGHT };

		Texture texture{ "ab.png" };
        Shader shader{ "a" };
		Mesh mesh1{ "gem", &shader, &texture };

		int timeLoc = shader.getUniformLocation( "time" );
		int transLoc = shader.getUniformLocation( "transform" );

		std::vector<Object> objects;
		Object object{ &mesh1, vec3( 0.0f, 0.0f, 0.0f ), vec3( 1.0f ) };
		objects.insert( objects.end(), { object } );

		Camera camera{};

		Renderer renderer{ &camera, objects };

		double currentTime = glfwGetTime();
		double deltaTime{};
		double timeElapsed{};
		int fps{};

        while ( !window.shouldClose() ) {
			if ( window.isKeyPressed( GLFW_KEY_E ) ) { camera.rot( -10.0f, vec3( 0.0f, 1.0f, 0.0f ) ); }
			camera.rot( 50.0f * deltaTime, vec3( 0.5f, 1.0f, 0.0f ) );
			camera.updateProjection( window.getAspectRatio() );
            Window::clear();
			
			renderer.render();

            window.swapBuffers();
            Window::pollEvents();
			if ( timeElapsed > 1.0 ) {
				fps = 1 / ( glfwGetTime() - currentTime );
				window.rename( fps );
				timeElapsed = 0;
			}
            shader.recompile();
			mesh1.reload();
			deltaTime = glfwGetTime() - currentTime;
			timeElapsed += deltaTime;
			currentTime = glfwGetTime();
        }
    }

    glfwTerminate();

    return 0;
}
