#include "Renderer.h"
#include "Object.h"
#include "Camera.h"
#include "Player.h"
#include "Scene.h"

#include <vector>
#include <iostream>
#include <functional>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <GLFW/glfw3.h>

namespace Engine {
	Renderer::Renderer( Scene& scene ) :
	scene_( scene )
	{

	}

	void Renderer::render()
	{	
		mat4 projectionView = scene_.player->cam->getProjectionView();
		for ( Object* o : scene_.staticObjects ) {
			auto model = o->getModel();
			mat4 mvp = projectionView * model;

			o->mesh->shader->use();

			o->mesh->shader->setUniformMatrix4fv( o->mesh->shader->getUniformLocation( "mvp" ), mvp );
			o->mesh->shader->setUniformMatrix4fv( o->mesh->shader->getUniformLocation( "model" ), model );
			o->mesh->shader->setUniform3fv( o->mesh->shader->getUniformLocation( "viewPos" ), scene_.player->cam->getPosition() );
;
			o->mesh->draw();
			o->mesh->drawBoundingBox();
		}

		for ( Object* o : scene_.dynamicObjects ) {
			o->updateModel();
			auto model = o->getModel();
			mat4 mvp = projectionView * model;

			o->mesh->shader->use();

			o->mesh->shader->setUniformMatrix4fv( o->mesh->shader->getUniformLocation( "mvp" ), mvp );
			o->mesh->shader->setUniformMatrix4fv( o->mesh->shader->getUniformLocation( "model" ), model );
			o->mesh->shader->setUniform3fv( o->mesh->shader->getUniformLocation( "viewPos" ), scene_.player->cam->getPosition() );
;
			o->mesh->draw();
			o->mesh->drawBoundingBox();
		}
	}

	void Renderer::renderUI()
	{
		mat4 ortho = scene_.player->cam->getOrtho();
		for ( Object* o : scene_.uiObjects ) {
			auto model = o->getModel();
			mat4 mvp = ortho * model;

			o->mesh->shader->use();

			o->mesh->shader->setUniformMatrix4fv( o->mesh->shader->getUniformLocation( "mvp" ), mvp );

			o->mesh->draw();
		}
	}
}
