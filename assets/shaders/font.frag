#version 330

out vec4 FragColor;

in vec2 TexCoord;

vec3 color = vec3( 0.188, 0.039, 0.141 );
vec3 color2 = vec3( 0.914, 0.329, 0.125 );

uniform sampler2D texture1;

void main() {
	vec4 tex = texture( texture1, TexCoord );
    tex = vec4( color2, tex.a * 0.7 );
	//tex = vec4( color2, 1.0 );
    FragColor = tex;
}
