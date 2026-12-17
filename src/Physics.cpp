#include "Physics.h"

#include "Mesh.h"
#include "Object.h"
#include "Player.h"
#include "Scene.h"
#include "Utils/Timer.h"
#include "debug.h"

#include <vector>
#include <iostream>

#include <GLFW/glfw3.h>

namespace Engine {
	
	Physics::Physics( Scene& scene, Utils::Timer& timer ) :
	scene_( scene ), timer_( timer )
	{
		
	}

	void Physics::step( const double& fixedDt )
	{
		for ( Object* s : scene_.staticObjects ) {
			vec3 colliderMin = s->mesh->bb.min + s->pos;
			vec3 colliderMax = s->mesh->bb.max + s->pos;
			if ( scene_.player->cam->pos.y < colliderMin.y + 1.0f ) {
				double depth = colliderMin.y + 1.0f - scene_.player->cam->pos.y;
				scene_.player->cam->move( vec3( 0, depth, 0 ) );
			} else if ( scene_.player->cam->pos.y > colliderMax.y - 0.2f ) {
				double depth = colliderMax.y - scene_.player->cam->pos.y - 0.2f;
				scene_.player->cam->move( vec3( 0, depth, 0 ) );
			}
			if ( scene_.player->cam->pos.x < colliderMin.x + 0.2f ) {
				double depth = colliderMin.x + 0.2f - scene_.player->cam->pos.x;
				scene_.player->cam->move( vec3( depth, 0, 0 ) );
			} else if ( scene_.player->cam->pos.x > colliderMax.x - 0.2f ) {
				double depth = scene_.player->cam->pos.x - colliderMax.x - 0.2f;
				scene_.player->cam->move( vec3( depth, 0, 0 ) );
			}
		}

		for ( Object* d : scene_.dynamicObjects ) {
			//d->updatePosition( vec3( 0, d->pos.y + ( sin( glfwGetTime() ) ) * 0.002f, 0 ) );
			//d->setPosition( d->pos + vec3( 0.0033f, 0, 0 ) );
			vec3 minPos = d->mesh->bb.min + d->pos;
			vec3 maxPos = d->mesh->bb.max + d->pos;
			for ( Object* s : scene_.staticObjects ) {
				vec3 colliderMin = s->mesh->bb.min + s->pos;
				vec3 colliderMax = s->mesh->bb.max + s->pos;
				double depth{};
				if ( !( minPos.y < colliderMin.y ) ) {
					d->move( vec3( 0, ( sin( glfwGetTime() ) ) * 0.01f, 0 ) );
				} else {
					depth = colliderMin.y - minPos.y;
					d->move( vec3( 0, depth, 0 ) );
				}
			}
		}
	}
}
