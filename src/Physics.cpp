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

		const vec3 eC 		   = eBB.getCenter() + e->pos;
		const vec3 aC 		   = aBB.getCenter() + a->pos;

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
		//depth = normalize( depth );
		depth *= minOverlap;
		//depth = minOverlap - min( vec3( 0 ), minOverlap * depth ) * depth;
		if ( length( depth ) > epsilon ) e->move( depth );
		e->mesh->color = vec3( 1.0f, 0.0f, 0.0f );
		return true;
	}

	void Physics::step( const double& fixedDt )
	{
		for ( Object* e : scene_.dynamicObjects ) {
			vec3 minPos = e->mesh->bb.min + e->pos;
			vec3 maxPos = e->mesh->bb.max + e->pos;

			bool grounded = false;
			for ( Object* a : scene_.staticObjects ) {
				vec3 colliderMin = a->mesh->bb.min + a->pos;
				vec3 colliderMax = a->mesh->bb.max + a->pos;
				bool isOnGround = e->onGround;
				vec3 depth{};
				if ( detectAABBCollision_( e, a, depth ) ) {
					if ( !grounded && depth.y > 0 ) {
						grounded = true;
						e->fallStart = timer_.getCurrentTime();
						e->fallTime = 0;
						e->velocity.y = 0;
					}
					//depth = colliderMax - minPos;
					//e->velocity += depth;
				} else {
					if ( grounded ) {
						e->fallStart = timer_.getCurrentTime();
					}
				}
			}
			vec3 accel = gravity * ( float )( e->fallTime * fixedDt );
			e->fallTime = timer_.getCurrentTime() - e->fallStart;
			e->velocity += accel;
			e->onGround = grounded;
			if ( length( e->velocity ) < epsilon ) e->velocity = vec3( 0 );
			e->move( e->velocity * ( float )fixedDt );
		}
	}
}
