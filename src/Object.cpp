#include "Object.h"
#include "Mesh.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Engine {
	Object::Object( Mesh* mesh, vec3 pos, vec3 s ) :
	mesh( mesh )
	{
		model_ = translate( model_, pos );
		model_ = scale( model_, s );
	}

	mat4 Object::getModel() const {
		return model_;
	}
}
