#version 330
out vec4 FragColor;

vec4 color = vec4( 0.188, 0.039, 0.141, 1 );

uniform float time;

float remap( float x, float x1, float x2, float y1, float y2 ) {
	return y1 + ( ( x - x1 ) * ( y2 - y1 ) ) / ( x2 - x1 );
}

void main() {
	vec2 pos = gl_FragCoord.xy;
	float ratio = 640.0 / 480.0;
	float size = 10;
	pos.x = remap( pos.x, 0, 640, ratio * -size, ratio * size );
	pos.y = remap( pos.y, 0, 480, 480.0 / 640.0 * -size, 480.0 / 640.0 * size );
	float threshold = 0.3;
	float graph = abs( pos.y * 9 - 10 * sin( time * 10 ) * sin( pos.x * time * 30 ) );
	graph = abs( pos.y - time * 0.0001 );
	//graph = abs( pos.y - 3 * time * sin( pos.x );
	//graph = abs( pos.y - mix( 0, sin( pos.x ) * time, 4 ) );
	//graph = abs( pos.y - sin( pos.x * 1.0 ) * 1 * time * 0.0001 );
	graph = abs( pos.y * 10 - sin( pos.x ) * time * 0.0009 );
	if ( graph <= threshold ) color = vec4( 0.914, 0.329, time*0.00005, 1.0 );
    gl_FragColor = color;
}
