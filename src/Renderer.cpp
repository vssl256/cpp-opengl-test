#include "Renderer.h"
#include "Object.h"
#include "Camera.h"

#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include <GLFW/glfw3.h>

namespace Engine {
	Renderer::Renderer( Camera* camera, std::vector<Object>& objects ) :
	camera_( camera ), objects_( objects )
	{
		for ( auto o : objects_ ) {
			switch ( o.type ) {
				case Type::STATIC:
					staticObjects_.push_back( o );
					break;
				case Type::DYNAMIC:
					dynamicObjects_.push_back( o );
					break;
				case Type::UI:
					uiObjects_.push_back( o );
					break;
				default:
					std::cerr << "Unknown object type: " << ( int )o.type << std::endl;
			}
		}
	}

	void Renderer::render()
	{	
		mat4 projectionView = camera_->getProjection() * camera_->getView();
		for ( auto o : staticObjects_ ) {
			auto model = o.getModel();
			mat4 mvp = projectionView * model;

			o.mesh->shader->use();

			o.mesh->shader->setUniformMatrix4fv( o.mesh->shader->getUniformLocation( "mvp" ), mvp );
			o.mesh->shader->setUniformMatrix4fv( o.mesh->shader->getUniformLocation( "model" ), model );
			o.mesh->shader->setUniform3fv( o.mesh->shader->getUniformLocation( "viewPos" ), camera_->getPosition() );
;
			o.mesh->draw();
			o.mesh->drawBoundingBox();
		}

		for ( auto o : dynamicObjects_ ) {
			o.updatePosition( vec3( 0, ( sin( glfwGetTime() ) + 1 ) * 0.2, 0 ) );
			auto model = o.getModel();
			//model = rotate( model, ( float )glfwGetTime(), vec3( 0.0f, 1.0f, 0.0f ) );
			mat4 mvp = projectionView * model;

			o.mesh->shader->use();

			o.mesh->shader->setUniformMatrix4fv( o.mesh->shader->getUniformLocation( "mvp" ), mvp );
			o.mesh->shader->setUniformMatrix4fv( o.mesh->shader->getUniformLocation( "model" ), model );
			o.mesh->shader->setUniform3fv( o.mesh->shader->getUniformLocation( "viewPos" ), camera_->getPosition() );
;
			o.mesh->draw();
			o.mesh->drawBoundingBox();
		}
	}

	void Renderer::renderUI()
	{
		mat4 projectionView = camera_->getOrtho();
		for ( auto o : uiObjects_ ) {
			auto model = o.getModel();
			mat4 mvp = projectionView * model;

			o.mesh->shader->use();

			o.mesh->shader->setUniformMatrix4fv( o.mesh->shader->getUniformLocation( "mvp" ), mvp );

			o.mesh->draw();
		}
	}
}
