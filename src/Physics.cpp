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

	const int& Physics::getTicks() const
	{
		return ticks_;
	}

	double timePassed{};
	double accumulator{};
	double dt{};
	double t1 = glfwGetTime();

	int steps{};

	void Physics::step( const double& fixedDt )
	{
			for ( Object* d : scene_.dynamicObjects ) {
				//d->updatePosition( vec3( 0, d->pos.y + ( sin( glfwGetTime() ) ) * 0.002f, 0 ) );
				d->move( vec3( 0, ( sin( glfwGetTime() ) ) * 0.004f, 0 ) );
				//d->setPosition( d->pos + vec3( 0.0033f, 0, 0 ) );
				vec3 maxPos = d->mesh->bb.max + d->pos;
				vec3 minPos = d->mesh->bb.min + d->pos;
				for ( Object* s : scene_.staticObjects ) {
				}
			}
	}
}
