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

	vec3 Physics::detectAABBCollision_( Object* e, Object* a )
	{
		vec3 aMin = a->mesh->bb.min + a->pos;
		vec3 aMax = a->mesh->bb.max + a->pos;

		vec3 eMin = e->mesh->bb.min + e->pos;
		vec3 eMax = e->mesh->bb.max + e->pos;
		vec3 eVel = e->velocity;

		bool collision{
			aMin.x <= eMax.x && aMax.x >= eMin.x &&
			aMin.y <= eMax.y && aMax.y >= eMin.y &&
			aMin.z <= eMax.z && aMax.z >= eMin.z
		};

		if ( collision ) {
			e->velocity = -eVel + eVel;
			e->mesh->color = vec3( 1.0f, 0.0f, 0.0f );
			return vec3( 1.0f );
		} else
			e->mesh->color = vec3( 1.0f );

		return vec3();
	}

	vec3 gravity{ 0, -9.81f, 0 };
	float scale{ 1.0f };

	void Physics::step( const double& fixedDt )
	{
		//for ( Object* s : scene_.staticObjects ) {
		//	vec3 colliderMin = s->mesh->bb.min + s->pos;
		//	vec3 colliderMax = s->mesh->bb.max + s->pos;
		//	if ( scene_.player->cam->pos.y < colliderMin.y + 1.0f ) {
		//		double depth = colliderMin.y + 1.0f - scene_.player->cam->pos.y;
		//		scene_.player->cam->move( vec3( 0, depth, 0 ) );
		//	} else if ( scene_.player->cam->pos.y > colliderMax.y - 0.2f ) {
		//		double depth = colliderMax.y - scene_.player->cam->pos.y - 0.2f;
		//		scene_.player->cam->move( vec3( 0, depth, 0 ) );
		//	}
		//	if ( scene_.player->cam->pos.x < colliderMin.x + 0.2f ) {
		//		double depth = colliderMin.x + 0.2f - scene_.player->cam->pos.x;
		//		scene_.player->cam->move( vec3( depth, 0, 0 ) );
		//	} else if ( scene_.player->cam->pos.x > colliderMax.x - 0.2f ) {
		//		double depth = scene_.player->cam->pos.x - colliderMax.x - 0.2f;
		//		scene_.player->cam->move( vec3( depth, 0, 0 ) );
		//	}
		//}

		for ( Object* d : scene_.dynamicObjects ) {
			//d->updatePosition( vec3( 0, d->pos.y + ( sin( glfwGetTime() ) ) * 0.002f, 0 ) );
			//d->setPosition( d->pos + vec3( 0.0033f, 0, 0 ) );
			vec3 minPos = d->mesh->bb.min + d->pos;
			vec3 maxPos = d->mesh->bb.max + d->pos;
			for ( Object* s : scene_.staticObjects ) {
				vec3 colliderMin = s->mesh->bb.min + s->pos;
				vec3 colliderMax = s->mesh->bb.max + s->pos;
				bool isOnGround = d->onGround;
				float depth{};
				vec3 accel = gravity * ( float )( d->fallTime * scale * fixedDt );
				if ( detectAABBCollision_( d, s ) != vec3( 1.0f ) ) {
					if ( isOnGround ) {
						d->onGround = false;
						d->fallStart = timer_.getCurrentTime();
					}
					d->fallTime = timer_.getCurrentTime() - d->fallStart;
					//d->move( vec3( 0, ( sin( glfwGetTime() ) ) * 0.01f, 0 ) );
					d->velocity += accel;
				} else {
					if ( !isOnGround ) {
						d->onGround = true;
						d->fallStart = timer_.getCurrentTime();
						d->fallTime = 0;
					}
					depth = colliderMax.y - minPos.y;
					d->move( vec3( 0, depth, 0 ) );
				}
				if ( length( d->velocity ) < 1e-5 ) d->velocity = vec3( 0 );
				//if ( depth > 0 ) d->velocity = vec3( 0 );
				d->move( d->velocity * ( float )fixedDt );
			}
		}
	}
}
