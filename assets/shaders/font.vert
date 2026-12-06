#version 330

layout ( location = 0 ) in vec2 aPos;
layout ( location = 1 ) in vec2 aTexCoord;

out vec2 TexCoord;

uniform mat4 mvp;
uniform mat4 ortho;

void main() {
    gl_Position =  vec4( vec3( aPos, 0.0 ), 1.0 );
    TexCoord = aTexCoord;
}
