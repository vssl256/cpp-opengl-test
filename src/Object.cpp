#include "Object.h"
#include "Mesh.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Engine {
	Object::Object( Mesh* mesh, vec3 pos, vec3 s, Type type ) :
	mesh( mesh ), type( type )
	{
		model_ = translate( model_, pos );
		model_ = scale( model_, s );
	}

	void Object::updatePosition( vec3 newPos )
	{
		pos = newPos;
	}

	void Object::updateModel()
	{
		model_ = translate( model_, pos );
	}

	mat4 Object::getModel() const
	{
		return model_;
	}
}
