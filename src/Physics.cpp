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

	bool detectVertCollision_( const vec3& point, const vec3& aMin, const vec3& aMax )
	{
		bool Cx{ aMin.x < point.x && aMax.x > point.x };
		bool Cy{ aMin.y < point.y && aMax.y > point.y };
		bool Cz{ aMin.z < point.z && aMax.z > point.z };

		if ( Cx && Cy && Cz ) return true;

		return false;
	}

	struct Edge {
		const vec3& p1;
		const vec3& p2;
	};

	bool detectEdgeCollision_( const std::vector<Edge>& edges, const vec3& aMin, const vec3& aMax )
	{
		for ( const auto& edge : edges ) {
			if ( detectVertCollision_( edge.p1, aMin, aMax ) || detectVertCollision_( edge.p2, aMin, aMax ) ) return true;
			vec3 diffVec = normalize( abs( edge.p1 - edge.p2 ) );
			if ( diffVec.x != 0 ) {
				if ( aMin.y < edge.p1.y && aMax.y > edge.p1.y &&
					 aMin.z < edge.p1.z && aMax.z > edge.p1.z &&

					 (
					 aMin.x > edge.p1.x && aMax.x < edge.p2.x &&
					 aMin.x > edge.p2.x && aMax.x < edge.p1.x 
					 ) &&

				  	 aMin.y < edge.p2.y && aMax.y > edge.p2.y &&
				  	 aMin.z < edge.p2.z && aMax.z > edge.p2.z ) return true;
			} else
			if ( diffVec.y != 0 ) {
				if ( aMin.x < edge.p1.x && aMax.x > edge.p1.x &&
					 aMin.z < edge.p1.z && aMax.z > edge.p1.z &&

					 (
					 aMin.y > edge.p1.y && aMax.y < edge.p2.y ||
					 aMin.y > edge.p2.y && aMax.y < edge.p1.y
					 ) &&

				  	 aMin.x < edge.p2.x && aMax.x > edge.p2.x &&
				  	 aMin.z < edge.p2.z && aMax.z > edge.p2.z ) return true;
			} else
			if ( diffVec.z != 0 ) {
				if ( aMin.y < edge.p1.y && aMax.y > edge.p1.y &&
					 aMin.x < edge.p1.x && aMax.x > edge.p1.x &&

					 (
					 aMin.z > edge.p1.z && aMax.z < edge.p2.z &&
					 aMin.z > edge.p2.z && aMax.z < edge.p1.z 
					 ) &&

				  	 aMin.y < edge.p2.y && aMax.y > edge.p2.y &&
				  	 aMin.x < edge.p2.x && aMax.x > edge.p2.x ) return true;
			}
		}

		return false;
	}

	vec3 Physics::detectAABBCollision_( Object* e, Object* a )
	{
		vec3 aMin = a->mesh->bb.min + a->pos;
		vec3 aMax = a->mesh->bb.max + a->pos;
		vec3 aExt = a->mesh->bb.getHalfExtents();

		vec3 eMin = e->mesh->bb.min + e->pos;
		vec3 eMax = e->mesh->bb.max + e->pos;
		vec3 eExt = e->mesh->bb.getHalfExtents();

		std::vector<vec3> verts{
			vec3( eMin.x, eMin.y, eMin.z ),
			vec3( eMin.x, eMin.y, eMax.z ),
			vec3( eMax.x, eMin.y, eMax.z ),
			vec3( eMax.x, eMin.y, eMin.z ),
			
			vec3( eMin.x, eMax.y, eMin.z ),
			vec3( eMin.x, eMax.y, eMax.z ),
			vec3( eMax.x, eMax.y, eMax.z ),
			vec3( eMax.x, eMax.y, eMin.z )
		};

		std::vector<Edge> edges {
			{ verts[ 0 ], verts[ 1 ] },
			{ verts[ 1 ], verts[ 2 ] },
			{ verts[ 2 ], verts[ 3 ] },
			{ verts[ 3 ], verts[ 0 ] },

			{ verts[ 4 ], verts[ 5 ] },
			{ verts[ 5 ], verts[ 6 ] },
			{ verts[ 6 ], verts[ 7 ] },
			{ verts[ 7 ], verts[ 4 ] },

			{ verts[ 0 ], verts[ 4 ] },
			{ verts[ 1 ], verts[ 5 ] },
			{ verts[ 2 ], verts[ 6 ] },
			{ verts[ 3 ], verts[ 7 ] }
		};

		bool collision{ false };
		collision = detectEdgeCollision_( edges, aMin, aMax );

		if ( collision ) {
			e->mesh->color = vec3( 1.0f, 0.0f, 0.0f );
			return vec3( 1.0f );
		} else
			e->mesh->color = vec3( 1.0f );

		return vec3();
	}

	vec3 gravity{ 0, -9.81f, 0 };
	float scale{ 0.0001f };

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
				vec3 accel = gravity * ( float )( d->fallTime * scale );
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
				d->move( d->velocity );
			}
		}
	}
}
