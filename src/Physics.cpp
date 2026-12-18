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

	vec3 Physics::detectAABBCollision_( Object* effector, Object* affector )
	{
		vec3 affectorMin = affector->mesh->bb.min + affector->pos;
		vec3 affectorMax = affector->mesh->bb.max + affector->pos;
		vec3 affectorExt = affector->mesh->bb.getHalfExtents();

		vec3 effectorMin = effector->mesh->bb.min + effector->pos;
		vec3 effectorMax = effector->mesh->bb.max + effector->pos;
		vec3 effectorExt = effector->mesh->bb.getHalfExtents();

		bool minCollision = effectorMin.x > affectorMin.x && effectorMin.y > affectorMin.y && effectorMin.z > affectorMin.z;
		bool maxCollision = effectorMax.x < affectorMax.x && effectorMax.y < affectorMax.y && effectorMax.z < affectorMax.z;

		bool nYCollision = effectorMin.y < affectorMax.y;// && effectorMin.y > affectorMin.y;
		bool pYCollision = effectorMax.y > affectorMin.y;// && effectorMax.y < affectorMax.y;
		bool nXCollision = effectorMin.x < affectorMax.x;// && effectorMin.x > affectorMin.x;
		bool pXCollision = effectorMax.x > affectorMin.x;// && effectorMax.x < affectorMax.x;
		bool nZCollision = effectorMin.z < affectorMax.z;// && effectorMin.z > affectorMin.z;
		bool pZCollision = effectorMax.z > affectorMin.z;// && effectorMax.z < affectorMax.z;

		bool YCollision = nYCollision || pYCollision;
		bool XCollision = nXCollision || pXCollision;
		bool ZCollision = nZCollision || pZCollision;

		bool collision = XCollision && YCollision && ZCollision;

		std::cout << XCollision << ' ' << YCollision << ' ' << ZCollision << ' ' << nXCollision << ' ' << nYCollision << ' ' << nZCollision << std::endl;

		if ( collision )
		{
			std::cout << "Collision!" << std::endl;	
		}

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
				detectAABBCollision_( d, s );
				vec3 colliderMin = s->mesh->bb.min + s->pos;
				vec3 colliderMax = s->mesh->bb.max + s->pos;
				bool isOnGround = d->onGround;
				double depth{};
				if ( !( minPos.y < colliderMin.y ) ) {
					if ( isOnGround ) {
						d->onGround = false;
						d->fallStart = timer_.getCurrentTime();
					}
					d->fallTime = timer_.getCurrentTime() - d->fallStart;
					//d->move( vec3( 0, ( sin( glfwGetTime() ) ) * 0.01f, 0 ) );
					d->velocity += ( gravity * ( float )( d->fallTime * scale ) );
				} else {
					if ( !isOnGround ) {
						d->onGround = true;
						d->fallStart = timer_.getCurrentTime();
						d->fallTime = 0;
					}
					depth = colliderMin.y - minPos.y;
					//d->velocity = ( vec3( 0, depth, 0 ) );
				}
				if ( length( d->velocity ) < 1e-5 ) d->velocity = vec3( 0 );
				//if ( depth > 0 ) d->velocity = vec3( 0 );
				d->move( d->velocity );
			}
		}
	}
}
