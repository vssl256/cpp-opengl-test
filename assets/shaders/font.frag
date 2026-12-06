#version 330

out vec4 FragColor;

in vec2 TexCoord;

vec4 color = vec4( 0.188, 0.039, 0.141, 1.0 );

uniform sampler2D texture1;

void main() {
	vec4 tex = texture( texture1, TexCoord );
    tex = vec4( 1.0, 0.0, 1.0, tex.a );
    FragColor = tex;
}
