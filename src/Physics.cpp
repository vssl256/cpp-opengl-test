#include "Physics.h"

#include "Mesh.h"
#include "Object.h"
#include "Player.h"
#include "Scene.h"
#include "debug.h"

#include <vector>
#include <iostream>

#include <GLFW/glfw3.h>

#define TPS 

namespace Engine {
	
	Physics::Physics( Scene& scene ) :
	scene_( scene )
	{

	}

	void Physics::step()
	{
		for ( Object* d : scene_.dynamicObjects ) {
			//d->updatePosition( vec3( 0, d->pos.y + ( sin( glfwGetTime() ) ) * 0.002f, 0 ) );
			d->move( vec3( 0, ( sin( glfwGetTime() ) ) * 0.004f, 0 ) );
			vec3 maxPos = d->mesh->bb.max + d->pos;
			vec3 minPos = d->mesh->bb.min + d->pos;
			debug::print_vec3( maxPos );
			if ( minPos.y < 0.0f ) {
				std::cout << "fuckyo" << std::endl;
				d->move( vec3( 0, -minPos.y, 0 ) );
			}
			for ( Object* s : scene_.staticObjects ) {
			}
		}
	}
}
