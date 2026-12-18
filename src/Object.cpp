#include "Object.h"
#include "Mesh.h"
#include "debug.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Engine {
	Object::Object( Mesh* mesh, vec3 pos, vec3 s, Type type ) :
	mesh( mesh ), pos( pos ), type( type ), size( s )
	{
		mesh->bb.resize( size );
		model_ = translate( model_, pos );
		model_ = scale( model_, s );
		defPos_ = pos;
	}

	void Object::reset()
	{
		pos = defPos_;
		velocity = defVel_;
		acceleration = defAcc_;
		fallStart = 0;
	}

	void Object::setPosition( vec3 newPos )
	{
		pos = newPos;
	}

	void Object::move( vec3 v )
	{
		pos += v;
		model_ = translate( model_, pos );
	}

	void Object::updateModel()
	{
		if ( model_[3] == vec4( pos, 1.0f ) ) return;
		model_[3] = vec4( pos, 1.0f );
	}
	
	mat4 Object::getModel() const
	{
		return model_;
	}
}
