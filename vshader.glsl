#version 330

in vec3 vPosition;
in vec3 vNormal;
in vec2 vTexCoord;

uniform mat4 M;
uniform mat4 V;
uniform mat4 P;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;

void
main()
{
    gl_Position =  P * V * M * vec4(vPosition, 1.0);
    FragPos = vec3(M * vec4(vPosition, 1.0));
    Normal = normalize(mat3(M) * vNormal);
    TexCoords = vTexCoord;
}
