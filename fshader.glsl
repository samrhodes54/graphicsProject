#version 330

in vec3 FragPos;
in vec3 Normal;
uniform vec3 LightPosition;
uniform vec3 CameraPosition;
uniform vec3 LightColor;
uniform vec3 AmbientColor;
uniform int enableTexture;

out vec4  fColor;

uniform vec3 materialAmbient;
uniform vec3 materialDiffuse;
uniform vec3 materialSpecular;
uniform float materialShininess;

uniform sampler2D textureSampler;
in vec2 TexCoord;

void
main()
{
    vec3 norm = normalize(Normal);

    vec3 lightDir = normalize(LightPosition - FragPos);

    vec3 viewDir = normalize(CameraPosition - FragPos);

    // ambient
    vec3 ambient = materialAmbient * AmbientColor;

    // diffuse
    float diffuseIntensity = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diffuseIntensity * materialDiffuse * LightColor;

    // specular
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), materialShininess);
    vec3 specular = spec * materialSpecular * LightColor;

    vec3 result = ambient + diffuse + specular;

    // only compute with texture coordinates if enabled
    if (enableTexture == 1) {
        vec4 texColor = texture(textureSampler, TexCoord);
        result = result * texColor.rgb;
    }

    // otherwise just use result
    fColor = vec4(result, 1.0);
}