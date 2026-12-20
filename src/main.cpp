#include "Window.h"
#include "Shader.h"
#include "Quad.h"
#include "Texture.h"
#include "Mesh.h"
#include "Object.h"
#include "Renderer.h"
#include "Camera.h"
#include "Font.h"
#include "Physics.h"
#include "Scene.h"

#include "Utils/Timer.h"

#include "debug.h"

#include <iostream>
#include <cmath>
#include <vector>
#include <functional>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define WIN_WIDTH 960
#define WIN_HEIGHT 540

#define CAM_SPEED 3.0f

constexpr int tps = 60;

using namespace Engine;
using namespace glm;

vec3 processMovement( Window* win, Camera* cam, double dt ) {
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

bool timestop = false;

void processInput( Window* win, std::vector<Object*> objects )
{
	if ( win->isKeyPressed( GLFW_KEY_R ) ) {
		win->resetKey( GLFW_KEY_R );
		for ( Object* o : objects ) {
			o->reset();
		}
	}
	if ( win->isKeyPressed( GLFW_KEY_T ) ) {
		win->resetKey( GLFW_KEY_T );
		timestop = !timestop;
	}
}

int main() 
{
    {
        Window window{ "C++ GLFW Window", WIN_WIDTH, WIN_HEIGHT };
		Utils::Timer timer;

		Shader fontShader{ "font" };
		Texture fontTexture{ "test_0.tga" };
		Font font{ "test.fnt", &fontShader, &fontTexture };
	   	Mesh textMesh{ &font, "Fucking slop v0.1. im going to kill myself" };
	   	Mesh textball{ &font, "ball sped" };

		Texture texture{ "real-penger.png" };
		Texture texture2{ "a.png" };
        Shader shader{ "a" };
		Shader psx{ "c" };
		Mesh mesh1{ "penger", &shader, &texture };
		Mesh mesh2{ "platform2", &shader, &texture2 };
		Mesh mesh3{ "cub", &shader, &texture2 };
		Mesh playerMesh{ "player", &shader, &texture2 };
		//Mesh mesh2{ "output", &shader, &texture2 };
		
		Mesh wallMesh1{ "wall1", &shader, &texture2 };
		Mesh wallMesh2{ "wall2", &shader, &texture2 };
		Mesh wallMesh3{ "wall3", &shader, &texture2 };
		Mesh wallMesh4{ "wall4", &shader, &texture2 };

		std::vector<Object*> objects;
		Object object{ &mesh1, vec3( 2.0f, mesh1.bb.min.y + 3.0f, 0.0f ), vec3( 1.0f ), Type::DYNAMIC };
		Object object3{ &mesh3, vec3( 0.0f, 2.0f, 0.0f ), vec3( 1.0f ), Type::DYNAMIC };
		Object object2{ &mesh2, vec3( 0.0f, 0.0f, 0.0f ), vec3( 1.0f ), Type::STATIC };
		Object text{ &textMesh, vec3( 0.0f, 0.0f, 0.0f ), vec3( 1.0f ), Type::UI };
		Object text2{ &textball, vec3( 800.0f, 0.0f, 0.0f ), vec3( 1.0f ), Type::UI };

		Object wall1{ &wallMesh1, vec3( 0 ), vec3( 1.0f ), Type::STATIC };
		Object wall2{ &wallMesh2, vec3( 0 ), vec3( 1.0f ), Type::STATIC };
		Object wall3{ &wallMesh3, vec3( 0 ), vec3( 1.0f ), Type::STATIC };
		Object wall4{ &wallMesh4, vec3( 0 ), vec3( 1.0f ), Type::STATIC };

		Camera camera{ vec3( 0.0f, -1.2f, -0.65f ) };
		Player player{ &playerMesh, vec3( 0.0f, 2.0f, 3.0f ), &camera };

		objects.insert( objects.end(), { &wall1, &wall2, &wall3, &wall4 } );
		objects.insert( objects.end(), { &object, &object2, &object3, &player, &text, &text2 } );


		Scene scene{ objects, &player };

		Renderer renderer{ scene };
		Physics physics{ scene, timer };

		double accumulator{};
		double fixedDt{ 1.0 / tps };

		int steps{};

        while ( !window.shouldClose() ) {
			timer.start();
			processInput( &window, objects );
			accumulator += timer.getDeltaTime();
			camera.rotate( window.getCursorOffset() );
			//camera.move( vec3( 0.0f, ( sin( glfwGetTime() * 2.0f ) ) * 0.0002f, 0.0f ) );
			player.move( processMovement( &window, &camera, timer.getDeltaTime() ) );
			camera.updateProjection( window.getAspectRatio() );
			camera.updateOrtho( window.getWidth(), window.getHeight() );
            Window::clear();
			
			glEnable( GL_DEPTH_TEST );

			renderer.render();

			glDisable( GL_DEPTH_TEST );

			renderer.renderUI();

            window.swapBuffers();
            Window::pollEvents();

			textball.reloadText( debug::vec3_to_string( player.pos ) + " pos " + debug::vec3_to_string( player.cam->pos ) + " cam" );
			while ( !timestop && accumulator >= fixedDt ) {
				physics.step( fixedDt );
				accumulator -= fixedDt;
				steps++;
			}

			if ( timer.getElapsedTime() > 1.0 ) {
				window.rename( std::to_string( steps ) + " TPS" );
				textMesh.reloadText( std::to_string( timer.getFPS() ) + " fps" );
				steps = 0;
			}
			scene.reload();

			timer.end();
        }
		std::cout << "Runned for " << timer.getRunningTime() << " seconds" << std::endl;
    }

    glfwTerminate();

    return 0;
}
