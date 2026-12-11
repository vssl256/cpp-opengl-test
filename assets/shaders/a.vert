#version 330

layout ( location = 0 ) in vec3 aPos;
layout ( location = 1 ) in vec2 aUV;
layout ( location = 2 ) in vec3 aNormal;

out vec2 UV;
out vec3 Normal;
out vec3 FragPos;

uniform mat4 mvp;
uniform mat4 model;

void main() {
    gl_Position = mvp * vec4( aPos, 1.0 );
	UV = aUV;
	FragPos = vec3( model * vec4( aPos, 1.0 ) );
	//Normal = aNormal;
	Normal = mat3( transpose( inverse( model ) ) ) * aNormal;
}
