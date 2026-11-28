#version 330
out vec4 FragColor;

in vec2 TexCoord;

vec3 color = vec3( 0.914, 0.329, 0.125 );
vec4 color2 = vec4( 0.188, 0.039, 0.141, 1.0 ); 

uniform sampler2D texture1;

float remap( float x, float x1, float x2, float y1, float y2 ) {
	return y1 + ( ( x - x1 ) * ( y2 - y1 ) ) / ( x2 - x1 );
}

void main() {
	vec4 tex = texture( texture1, TexCoord );
	//tex.rgb -= color.rgb;
    gl_FragColor = tex;
}
