#include "Window.h"
#include "Shader.h"
#include "Quad.h"
#include "Texture.h"
#include "Mesh.h"
#include "Object.h"
#include "Renderer.h"
#include "Camera.h"
#include "Utils/File.h"

#include <iostream>
#include <cmath>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define WIN_WIDTH 960
#define WIN_HEIGHT 540

#define CAM_SPEED 3.0f

using namespace Engine;
using namespace glm;

vec3 processInput( Window* win, Camera* cam, double& dt ) {
	const float camSpeed = CAM_SPEED * dt;
	vec3 direction( 0.0f );

	if ( win->isKeyPressed( GLFW_KEY_W ) )
		direction += cam->getFront();

	if ( win->isKeyPressed( GLFW_KEY_S ) )
		direction -= cam->getFront();

	if ( win->isKeyPressed( GLFW_KEY_A ) )
		direction -= cam->getRight();

	if ( win->isKeyPressed( GLFW_KEY_D ) )
		direction += cam->getRight();

	direction.y = 0.0f;
	
	if ( win->isKeyPressed( GLFW_KEY_SPACE ) )
		direction += cam->getUp();

	if ( win->isKeyPressed( GLFW_KEY_LEFT_SHIFT ) )
		direction -= cam->getUp();

	if ( length( direction ) == 0 ) return vec3( 0.0f );
	direction = normalize( direction );
	return direction * camSpeed;
}

int main() 
{
    {
        Window window{ "C++ GLFW Window", WIN_WIDTH, WIN_HEIGHT };
		Utils::File file{ "assets/fonts/", "font2.json" };
		FontData data{ file.parseFont() };

		Texture texture{ "real-penger.png" };
		Texture texture2{ "a.png" };
        Shader shader{ "a" };
		Mesh mesh1{ "penger", &shader, &texture };
		Mesh mesh2{ "platform", &shader, &texture2 };
		//Mesh mesh2{ "output", &shader, &texture2 };

		int timeLoc = shader.getUniformLocation( "time" );
		int transLoc = shader.getUniformLocation( "transform" );

		std::vector<Object> objects;
		Object object{ &mesh1, vec3( 0.0f, -0.65f, 0.0f ), vec3( 1.0f ) };
		Object object2{ &mesh2, vec3( 0.0f, -0.65f, 0.0f ), vec3( 1.0f ) };

		//int size = 10;
		//for ( int x = -size; x <= size; x++ ) {
		//	for ( int y = -size; y <= size; y++ ) {
		//		for ( int z = -size; z <= size; z++ ) {
		//			vec3 point = vec3( x, y, z );
		//			float dist = distance( point, vec3( 0 ) );
		//			if ( dist >= 10.0f || dist <= 9.0f ) continue;
		//			Object ob{ &mesh1, vec3( x*0.1f, y*0.1f, z*0.1f ), vec3( 0.03f ) };
		//			objects.push_back( ob );
		//		}
		//	}
		//}
		//objects.push_back( object );
		std::cout << objects.size() << std::endl;

		objects.insert( objects.end(), { object, object2 } );

		Camera camera{ vec3( 0.0f, 0.0f, 3.0f ) };

		Renderer renderer{ &camera, objects };

		double currentTime = glfwGetTime();
		double deltaTime{};
		double timeElapsed{};
		int fps{};

        while ( !window.shouldClose() ) {
			camera.rotate( window.getCursorOffset() );
			camera.updateView( processInput( &window, &camera, deltaTime ) );
			camera.updateProjection( window.getAspectRatio() );
			camera.updateOrtho( window.getWidth(), window.getHeight() );
            Window::clear();
			
			glEnable( GL_DEPTH_TEST );

			renderer.render();

			glDisable( GL_DEPTH_TEST );

            window.swapBuffers();
            Window::pollEvents();
			if ( timeElapsed > 1.0 ) {
				fps = 1 / ( glfwGetTime() - currentTime );
				std::cout << fps << std::endl;
				window.rename( fps );
				timeElapsed = 0;
			}
			texture.reload();
			shader.recompile();
			mesh1.reload();
			mesh2.reload();
			deltaTime = glfwGetTime() - currentTime;
			timeElapsed += deltaTime;
			currentTime = glfwGetTime();
        }
    }

    glfwTerminate();

    return 0;
}
