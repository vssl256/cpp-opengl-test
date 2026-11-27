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

		int timeLoc = shader.getUniformLocation( "time" );
		int transLoc = shader.getUniformLocation( "transform" );

		std::vector<vec3> vertices;
		vertices.insert( vertices.end(), {
			vec3( 0.0f, -1.0f, 0.0f ),
			vec3( -0.866025f, -0.5f, 0.0f ),
			vec3( -0.866025f, 0.5f, 0.0f ),
			vec3( 0.0f, 1.0f, 0.0f ),
			vec3( 0.866025f, 0.5f, 0.0f ),
			vec3( 0.866025f, -0.5f, 0.0f )
		} );

		std::vector<vec2> uvs;
		uvs.insert( uvs.end(), {
			vec2( 0.433013f, 1.0f ),
			vec2( 0.0f, 0.25f ),
			vec2( 0.866025f, 0.25f ),
			vec2( 0.866025f, 0.75f ),
			vec2( 0.0f, 0.75f ),
			vec2( 0.433013f, 0.0f )
		} );

		std::vector<uvec3> faces;
		faces.insert( faces.end(), {
			uvec3( 3, 1, 1 ), uvec3( 5, 2, 1 ), uvec3( 1, 3, 1 ),
			uvec3( 1, 3, 1 ), uvec3( 2, 4, 1 ), uvec3( 3, 1, 1 ),
			uvec3( 3, 1, 1 ), uvec3( 4, 5, 1 ), uvec3( 5, 2, 1 ),
			uvec3( 5, 2, 1 ), uvec3( 6, 6, 1 ), uvec3( 1, 3, 1 )
		} );

		std::vector<Object> objects;
		Mesh mesh{ std::move( vertices ), std::move( uvs ), std::move( faces ), &shader, &texture };
		Object object{ &mesh, vec3( 0.5f, 0.0f, 0.2f ), vec3( 1.0f ) };
		Object object2{ &mesh, vec3( -0.5f, 0.0f, 0.0f ), vec3( 0.5f ) };
		objects.insert( objects.end(), { object, object2 } );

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
			deltaTime = glfwGetTime() - currentTime;
			timeElapsed += deltaTime;
			currentTime = glfwGetTime();
        }
    }

    glfwTerminate();

    return 0;
}
