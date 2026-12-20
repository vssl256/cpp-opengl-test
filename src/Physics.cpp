#include "Physics.h"

#include "Mesh.h"
#include "Object.h"
#include "Player.h"
#include "Scene.h"
#include "Utils/Timer.h"
#include "debug.h"

#include <vector>
#include <iostream>
#include <cmath>

#include <GLFW/glfw3.h>

namespace Engine {
	
	Physics::Physics( Scene& scene, Utils::Timer& timer ) :
	scene_( scene ), timer_( timer )
	{
		
	}

	bool Physics::detectAABBCollision_( Object* const e, Object* const a, vec3& depth )
	{
		const BoundingBox& eBB = e->mesh->bb;
		const BoundingBox& aBB = a->mesh->bb;

		const vec3 eHE 		   = eBB.getHalfExtents();
		const vec3 aHE 		   = aBB.getHalfExtents();

		const vec3 eC 		   = eBB.getCenter();
		const vec3 aC 		   = aBB.getCenter();

		vec3 aMin = aBB.min + a->pos;
		vec3 aMax = aBB.max + a->pos;

		vec3 eMin = eBB.min + e->pos;
		vec3 eMax = eBB.max + e->pos;

		bool collision{
			aMin.x <= eMax.x && aMax.x >= eMin.x &&
				aMin.y <= eMax.y && aMax.y >= eMin.y &&
				aMin.z <= eMax.z && aMax.z >= eMin.z
		};

		if ( !collision ) {
			e->mesh->color = vec3( 1.0f );
			return false;
		}

		vec3 overlap = min( eMax, aMax ) - max( eMin, aMin );
		if ( overlap.x <= 0 || overlap.y <= 0 || overlap.z <= 0 ) {
			return false;
		}

		vec3 offset{ overlap };

		float minOverlap = std::min( std::min( overlap.x, overlap.y ), overlap.z );
		if ( overlap.x == minOverlap ) {
			depth = vec3( ( eC.x < aC.x ) ? -1.0f : 1.0f, 0, 0 );
		} else if ( overlap.y == minOverlap ) {
			depth = vec3( 0, ( eC.y < aC.y ) ? -1.0f : 1.0f, 0 );
		} else if ( overlap.z == minOverlap ) {
			depth = vec3( 0, 0, ( eC.z < aC.z ) ? -1.0f : 1.0f );
		}
		depth = normalize( depth );
		depth *= minOverlap;

		e->velocity = vec3( 0 );
		e->mesh->color = vec3( 1.0f, 0.0f, 0.0f );
		return true;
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
				vec3 depth{};
				if ( detectAABBCollision_( d, s, depth ) ) {
					if ( !isOnGround ) {
						d->onGround = true;
						d->fallStart = timer_.getCurrentTime();
						d->fallTime = 0;
					}
					//depth = colliderMax - minPos;
					d->velocity += depth;
				} else {
					if ( isOnGround ) {
						d->onGround = false;
						d->fallStart = timer_.getCurrentTime();
					}
				}
			}
			if ( length( d->velocity ) < 1e-5 ) d->velocity = vec3( 0 );
			d->move( d->velocity * ( float )fixedDt );
		}
	}
}
