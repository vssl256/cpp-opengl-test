#include "Window.h"
#include "Shader.h"
#include "Quad.h"
#include "Texture.h"
#include "Mesh.h"
#include "Object.h"
#include "Renderer.h"
#include "Camera.h"
#include "Font.h"
#include "debug.h"

#include <iostream>
#include <cmath>
#include <vector>
#include <functional>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Utils/File.h"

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

		Shader fontShader{ "font" };
		Texture fontTexture{ "test_0.tga" };
		Font font{ "test.fnt", &fontShader, &fontTexture };
	   	Mesh textMesh{ &font, "Fucking slop v0.1. im going to kill myself" };

		Texture texture{ "real-penger.png" };
		Texture texture2{ "a.png" };
        Shader shader{ "a" };
		Shader psx{ "c" };
		Mesh mesh1{ "penger", &psx, &texture };
		Mesh mesh2{ "platform", &psx, &texture2 };
		Mesh mesh3{ "cub", &psx, &texture2 };
		//Mesh mesh2{ "output", &shader, &texture2 };
		
		int timeLoc = shader.getUniformLocation( "time" );
		int transLoc = shader.getUniformLocation( "transform" );

		std::vector<std::reference_wrapper<Object>> objects;
		Object object{ &mesh1, vec3( 0.0f, 0.0f, 0.0f ), vec3( 1.0f ), Type::DYNAMIC };
		Object object2{ &mesh2, vec3( 0.0f, 0.0f, 0.0f ), vec3( 1.0f ), Type::STATIC };
		Object object3{ &mesh3, vec3( mesh2.bb.getCenter() ), vec3( 1.0f ), Type::DYNAMIC };
		Object text{ &textMesh, vec3( 0.0f, 0.0f, 0.0f ), vec3( 1.0f ), Type::UI };

		objects.insert( objects.end(), { object, object2, object3, text } );


		Camera camera{ vec3( 0.0f, 0.70f, 3.0f ) };

		Renderer renderer{ &camera, objects };

		double currentTime = glfwGetTime();
		double deltaTime{};
		double timeElapsed{};
		int frames{};
		int fps{};

        while ( !window.shouldClose() ) {
			camera.rotate( window.getCursorOffset() );
			camera.move( vec3( 0.0f, ( sin( glfwGetTime() * 2.0f ) ) * 0.0002f, 0.0f ) );
			camera.updateView( processInput( &window, &camera, deltaTime ) );
			camera.updateProjection( window.getAspectRatio() );
			camera.updateOrtho( window.getWidth(), window.getHeight() );
			object.updatePosition( vec3( 0, ( sin( glfwGetTime() ) + 1 ) * 0.2f, 0 ) );
            Window::clear();
			
			glEnable( GL_DEPTH_TEST );

			renderer.render();

			glDisable( GL_DEPTH_TEST );

			renderer.renderUI();

            window.swapBuffers();
            Window::pollEvents();
			frames++;
			if ( timeElapsed > 1.0 ) {
				//fps = 1 / deltaTime / timeElapsed;
				//window.rename( fps / timeElapsed );
				fps = frames / timeElapsed;
				textMesh.reloadText( std::to_string( fps ) + " fps" );
				frames = 0;
				timeElapsed = 0;
			}
			fontShader.recompile();
			shader.recompile();
			psx.recompile();
			mesh1.reload();
			mesh2.reload();
			mesh3.reload();
			deltaTime = glfwGetTime() - currentTime;
			timeElapsed += deltaTime;
			currentTime = glfwGetTime();
        }
    }

    glfwTerminate();

    return 0;
}
