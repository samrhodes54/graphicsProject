#version 330

uniform mat4 M;

in vec3 vPosition;

void
main()
{
    gl_Position =  M*vec4(vPosition, 1.0);
}
