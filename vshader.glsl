#version 330

in vec3 vPosition;
in vec3 vNormal;

out vec3 fN; // fragNormal
out vec3 fE; // direction to the viewer (eye)
out vec3 fL; // direction to the light

uniform mat4 M;
uniform mat4 V;
uniform mat4 P;
uniform vec3 LightPosition;
uniform vec3 CameraPosition;

void
main()
{
    fN = normalize(mat3(M) * vNormal);
    fE = normalize(CameraPosition - vPosition);  // Eye direction (camera to vertex)
    fL = normalize(LightPosition - vPosition);  // Light direction (light to vertex)
    //if (LightPosition.w != 0.0) {
    //    fL = LightPosition.xyz - vPosition;
    //}

    gl_Position =  P * V * M * vec4(vPosition, 1.0);
}
