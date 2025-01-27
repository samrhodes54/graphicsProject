#version 330

in vec3 vPosition;
in vec3 vNormal;

uniform mat4 M;
uniform mat4 V;
uniform mat4 P;
uniform int enableTexture;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;
uniform float Math_PI = 3.14159265358979323846;
uniform float radius = 0.5;

void
main()
{
    gl_Position =  P * V * M * vec4(vPosition, 1.0);
    FragPos = vec3(M * vec4(vPosition, 1.0));
    Normal = normalize(mat3(M) * vNormal);

    float x_s = vPosition.x;
    float y_s = vPosition.y;
    float z_s = vPosition.z;

    x_s = x_s / radius;
    y_s = y_s / radius;
    z_s = z_s / radius;

    // Horizontal coordinate: atan on x and z to avoid mirroring
    float s = atan(x_s, z_s) / (2.0 * Math_PI) + 0.5; // Wrap between 0 and 1

    // Vertical coordinate: asin on y_s, and flip vertically by subtracting from 1
    float t = asin(y_s) / Math_PI + 0.5;  // Wrap between 0 and 1
    t = 1.0 - t; // Flip vertically (if needed)


    // The final texture coordinates are the flipped ones
    TexCoord = vec2(s, t);


    //Normal = vNormal;
}