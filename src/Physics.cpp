#include "Physics.h"

#include "Mesh.h"
#include "Object.h"
#include "Player.h"

#include <vector>
#include <iostream>

#include <GLFW/glfw3.h>

#define TPS 

namespace Engine {
	
	Physics::Physics( std::vector<Object*> objects, Player* player ) :
	player_( player )
	{
		for ( Object* o : objects ) {
			switch ( o->type ) {
				case ( Type::STATIC ):
					staticObjects_.push_back( o );
					break;
				case ( Type::DYNAMIC ):
					dynamicObjects_.push_back( o );
					break;
				case ( Type::UI ):
					std::cout << "Skipping UI object\n";
					break;
				default:
					std::cerr << "Undefined object type: " << ( int )o->type << std::endl;
			}
		}
	}

	void Physics::step()
	{
		for ( Object* d : dynamicObjects_ ) {
			d->updatePosition( vec3( 0, ( sin( glfwGetTime() ) + 1 ) * 0.2f, 0 ) );
			vec3 maxPos = d->mesh->bb.max + d->pos;
			vec3 minPos = d->mesh->bb.min + d->pos;
			if ( minPos.y < 0.0f ) {
				d->updatePosition( vec3( 0, d->pos.y - minPos.y, 0 ) );
			}
			for ( Object* s : staticObjects_ ) {
			}
		}
	}
}
