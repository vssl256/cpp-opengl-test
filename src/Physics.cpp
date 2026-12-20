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
		for ( Object* d : scene_.dynamicObjects ) {
			vec3 minPos = d->mesh->bb.min + d->pos;
			vec3 maxPos = d->mesh->bb.max + d->pos;

			vec3 accel = gravity * ( float )( d->fallTime * scale * fixedDt );
			d->fallTime = timer_.getCurrentTime() - d->fallStart;
			d->velocity += accel;
			for ( Object* s : scene_.staticObjects ) {
				vec3 colliderMin = s->mesh->bb.min + s->pos;
				vec3 colliderMax = s->mesh->bb.max + s->pos;
				bool isOnGround = d->onGround;
				float depth{};
				if ( detectAABBCollision_( d, s ) != vec3( 1.0f ) ) {
					if ( isOnGround ) {
						d->onGround = false;
						d->fallStart = timer_.getCurrentTime();
					}
				} else {
					if ( !isOnGround ) {
						d->onGround = true;
						d->fallStart = timer_.getCurrentTime();
						d->fallTime = 0;
					}
					depth = colliderMax.y - minPos.y;
					d->move( vec3( 0, depth, 0 ) );
				}
			}
			if ( length( d->velocity ) < 1e-5 ) d->velocity = vec3( 0 );
			d->move( d->velocity * ( float )fixedDt );
		}
	}
}
