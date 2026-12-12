#include "Physics.h"

#include "Mesh.h"
#include "Object.h"
#include "Player.h"
#include "Scene.h"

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
			d->updatePosition( vec3( 0, ( sin( glfwGetTime() ) + 1 ) * 0.2f, 0 ) );
			vec3 maxPos = d->mesh->bb.max + d->pos;
			vec3 minPos = d->mesh->bb.min + d->pos;
			if ( minPos.y < 0.0f ) {
				d->updatePosition( vec3( 0, d->pos.y - minPos.y, 0 ) );
			}
			for ( Object* s : scene_.staticObjects ) {
			}
		}
	}
}
