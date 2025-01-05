#version 330

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 LightPosition;
uniform vec3 CameraPosition;
uniform vec3 LightColor;
uniform vec3 AmbientColor;
uniform bool UseTexture;

out vec4  fColor;

uniform vec3 materialAmbient;
uniform vec3 materialDiffuse;
uniform vec3 materialSpecular;
uniform float materialShininess;

uniform sampler2D texture1;

void
main()
{
    vec3 norm = normalize(Normal);

    vec3 lightDir = normalize(LightPosition - FragPos);

    vec3 viewDir = normalize(CameraPosition - FragPos);

    // ambient component
    vec3 ambient = materialAmbient * AmbientColor;

    // diffuse component
    float diffuseIntensity = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diffuseIntensity * materialDiffuse * LightColor;

    // Specular component
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), materialShininess);
    vec3 specular = spec * materialSpecular * LightColor;

    vec3 result = ambient + diffuse + specular;

    vec4 texColor = texture(texture1, TexCoords);
    fColor = vec4(result, 1.0) * texColor;
}
