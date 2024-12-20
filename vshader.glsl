#version 330

uniform mat4 M;
uniform mat4 V;
uniform mat4 P;

in vec3 vPosition;

void
main()
{
    gl_Position =  P * V * M * vec4(vPosition, 1.0);
}
