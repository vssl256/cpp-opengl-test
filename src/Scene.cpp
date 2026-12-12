#include "Scene.h"

#include "Object.h"
#include "Player.h"

#include <vector>
#include <iostream>

namespace Engine {
	Scene::Scene( std::vector<Object*> objects, Player* player ) :
	player( player )
	{
		for ( Object* o : objects ) {
			switch ( o->type )
			{
				case ( Type::STATIC ):
					staticObjects.push_back( o );
					break;

				case ( Type::DYNAMIC ):
					dynamicObjects.push_back( o );
					break;

				case ( Type::UI ):
					uiObjects.push_back( o );
					break;

				default:
					std::cerr << "Couldn't identify object: " + ( int )o->type << std::endl;
					break;
			}
		}
	}
}
