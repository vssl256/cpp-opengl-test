#include "Scene.h"

#include "Object.h"
#include "Player.h"
#include "Shader.h"
#include "Texture.h"
#include "Mesh.h"

#include <vector>
#include <unordered_set>
#include <iostream>

namespace Engine {
	Scene::Scene( std::vector<Object*> objects, Player* player ) :
	player( player )
	{
		for ( Object* o : objects ) {
			uniqueShaders_.insert( o->mesh->shader );
			uniqueTextures_.insert( o->mesh->texture );
			if ( o->type != Type::UI ) uniqueMeshes_.insert( o->mesh );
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

	void Scene::reload()
	{
		for ( Shader* s : uniqueShaders_ ) {
			s->recompile();
		}
		for ( Texture* t : uniqueTextures_ ) {
			t->reload();
		}
		for ( Mesh* m : uniqueMeshes_ ) {
			m->reload();
		}
	}
}
