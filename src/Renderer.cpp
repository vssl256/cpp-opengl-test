#include "Renderer.h"
#include "Object.h"
#include "Camera.h"

#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include <GLFW/glfw3.h>

namespace Engine {
	Renderer::Renderer( Camera* camera, std::vector<Object> objects, std::vector<Object> uiObjects ) :
	camera_( camera ), objects_( std::move( objects ) ), uiObjects_( std::move( uiObjects ) )
	{

	}

	void Renderer::render()
	{	
		mat4 projectionView = camera_->getProjection() * camera_->getView();
		for ( auto o : objects_ ) {
			auto model = o.getModel();
			//model = rotate( model, ( float )glfwGetTime(), vec3( 0.0f, 1.0f, 0.0f ) );
			mat4 mvp = projectionView * model;

			o.mesh->shader->setUniformMatrix4fv( o.mesh->shader->getUniformLocation( "mvp" ), mvp );
			o.mesh->shader->setUniformMatrix4fv( o.mesh->shader->getUniformLocation( "model" ), model );
			o.mesh->shader->setUniform3fv( o.mesh->shader->getUniformLocation( "viewPos" ), camera_->getPosition() );
;
			o.mesh->draw();
		}
	}

	void Renderer::renderUI()
	{
		mat4 projectionView = camera_->getOrtho();
		for ( auto o : uiObjects_ ) {
			auto model = o.getModel();
			mat4 mvp = projectionView * model;

			o.mesh->shader->setUniformMatrix4fv( o.mesh->shader->getUniformLocation( "mvp" ), mvp );
			o.mesh->shader->setUniformMatrix4fv( o.mesh->shader->getUniformLocation( "ortho" ), camera_->getOrtho() );

			o.mesh->draw();
		}
	}
}
