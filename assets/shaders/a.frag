#version 330

out vec4 FragColor;

in vec2 UV;
in vec3 Normal;
in vec3 FragPos;

//vec3 color = vec3( 0.914, 0.329, 0.125 );
vec3 color2 = vec3( 0.188, 0.039, 0.141 );

vec3 lightColor = vec3( 1.0, 1.0, 1.0 );
float ambientStrength = 0.0;

uniform vec3 viewPos;
uniform vec3 color;

vec3 norm = normalize( Normal );
vec3 lightPos = vec3( 0.0, 3.0, 2.0 );
vec3 lightDir = normalize( lightPos - FragPos );
float diff = max( dot( norm, lightDir ), 0.0 );
vec3 diffuse = diff * lightColor;
vec3 ambient = ambientStrength * lightColor;

uniform sampler2D texture1;

float specularStrength = 0.4;
vec3 viewDir = normalize( viewPos - FragPos );
vec3 reflectDir = reflect( -lightDir, norm );
float spec = pow( max( dot( viewDir, reflectDir ), 0.0 ), 32 );

void main()
{
	if ( diff <= 0.0 ) spec = 0.0;
	float dist = length( FragPos - viewPos );
	vec3 specular = specularStrength * spec * lightColor;
	vec4 tex = texture( texture1, UV );
	tex.rgb *= color;
	//tex = vec4( 1.0, 0.0, 1.0, 1.0 );


	vec3 result = ( ambient + diffuse + specular ) * tex.rgb;

	float f = dist * 0.1;
	float fog = clamp( exp( -f ), 0.0, 1.0 );
	vec3 finalResult = mix( vec3( 0.0, 0.0, 0.0 ), result, fog );
    FragColor = vec4( finalResult, tex.a );
	//FragColor = vec4( normalize( Normal ) * 0.5 + 0.5, 1.0 );
}
