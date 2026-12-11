#version 330

layout ( location = 0 ) in vec3 aPos;
layout ( location = 1 ) in vec2 aUV;
layout ( location = 2 ) in vec3 aNormal;

out vec2 UV;
out vec3 Normal;
out vec3 FragPos;

uniform mat4 mvp;
uniform mat4 model;

vec2 uSnapGrid = vec2( 1920.0 / 16.0, 1080.0 / 16.0 );

void main() {
	vec4 pos = mvp * vec4( aPos, 1.0 );

	//if ( pos.w > 0.0 ) {
	//	vec2 ndc = pos.xy / pos.w;
	//	ndc = floor( ndc * uSnapGrid + 0.5 ) / uSnapGrid;
	//	pos.xy = ndc * pos.w;
	//}
	int a = 1000;
	if ( pos.w > 0.0 )
	pos.xy = floor( pos.xy / pos.w * a + 0.5 ) * pos.w / a;

    gl_Position = pos;
	UV = aUV;
	FragPos = vec3( model * vec4( aPos, 1.0 ) );
	//Normal = aNormal;
	Normal = mat3( transpose( inverse( model ) ) ) * aNormal;
}
