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

void processInput( Window* win, Camera* cam, double& dt ) {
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
	
	if ( win->isKeyPressed( GLFW_KEY_SPACE ) )
		direction += cam->getUp();

	if ( win->isKeyPressed( GLFW_KEY_LEFT_SHIFT ) )
		direction -= cam->getUp();

	if ( length( direction ) == 0 ) return;
	direction = normalize( direction );
	cam->move( direction * camSpeed );
}

void processInputSchizo( Window* win, Camera* cam, double& dt ) {
	vec3 direction( 0.0f );

	float z{
		( float )win->isKeyPressed( GLFW_KEY_W ) -
		( float )win->isKeyPressed( GLFW_KEY_S )
	};
	float x{
		( float )win->isKeyPressed( GLFW_KEY_D ) -
		( float )win->isKeyPressed( GLFW_KEY_A )
	};
	float y{
		( float )win->isKeyPressed( GLFW_KEY_SPACE ) -
		( float )win->isKeyPressed( GLFW_KEY_LEFT_SHIFT )
	};

	vec3 front{ cam->getFront() };
	vec3 right{ cam->getRight() };
	vec3 up{ cam->getUp() };

	direction +=	front 	* z +
					right 	* x +
					up		* y;

	if ( length( direction ) < 0.0001 ) return;
	direction = normalize( direction );
	cam->move( direction * CAM_SPEED * ( float )dt );
}

int main() 
{
    {
        Window window{ "C++ GLFW Window", WIN_WIDTH, WIN_HEIGHT };
		Utils::File file{ "assets/fonts/", "font2.json" };
		FontData data{ file.parseFont() };

		Texture texture{ "a.png" };
		//Texture texture2{ "2b.png" };
        Shader shader{ "a" };
		Mesh mesh1{ "morbin", &shader, &texture };
		//Mesh mesh2{ "output", &shader, &texture2 };

		int timeLoc = shader.getUniformLocation( "time" );
		int transLoc = shader.getUniformLocation( "transform" );

		std::vector<Object> objects;
		Object object{ &mesh1, vec3( 0.0f, -0.65f, 0.0f ), vec3( 1.0f ) };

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

		objects.insert( objects.end(), { object } );

		Camera camera{ vec3( 0.0f, 0.0f, 3.0f ) };

		Renderer renderer{ &camera, objects };

		double currentTime = glfwGetTime();
		double deltaTime{};
		double timeElapsed{};
		int fps{};

        while ( !window.shouldClose() ) {
			processInput( &window, &camera, deltaTime );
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
				window.rename( fps );
				timeElapsed = 0;
			}
			texture.reload();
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
