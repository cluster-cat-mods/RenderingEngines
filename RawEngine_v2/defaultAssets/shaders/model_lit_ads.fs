#version 400 core
out vec4 FragColor;
in vec3 fPos;
in vec3 fTan;
in vec3 fNor;
in vec3 fBit;
in vec2 uv;
in mat3 tbn;

struct Material
{
    sampler2D textureMap;
    sampler2D normalMap;
    sampler2D specularMap;
    vec4 color;
    float shininess;
};
uniform Material material;

uniform float ambientIntensity;
uniform vec4 ambientColor;
uniform int lightCount;
uniform vec3 cameraPosition;

struct Light
{
    vec4 color;
    vec3 position;
    float strength;
};
uniform Light lights[20];

void main()
{
    FragColor = vec4(0.0);
    vec4 diffuseColor = texture(material.textureMap, uv) * material.color;
    vec3 normal = texture(material.normalMap, uv).rgb;
    normal = normal * 2.0 - 1.0;
    float specularIntensity = texture(material.specularMap, uv).r;

    diffuseColor.a = 1;
    vec4 Ambient = ambientIntensity * ambientColor * diffuseColor;
    Ambient.a = 1;
    FragColor += Ambient;
    for (int i = 0; i < lightCount; i++)
    {
        float dist = length(lights[i].position - fPos);
        vec3 direction = normalize(lights[i].position - fPos);
        float attenuation = 1 / (1.0 + 0.7 * dist + 1.8 * dist * dist);
        vec4 Diffuse = max(dot(tbn * direction, normal), 0) * lights[i].color * diffuseColor;
        vec3 reflection = reflect(tbn * -direction, normal);
        vec3 camDirection = normalize(cameraPosition - fPos);
        float specular = pow(max(dot(tbn * camDirection, reflection), 0), max(material.shininess, 0.0000001f));
        vec4 Specular = specularIntensity * specular * lights[i].color * diffuseColor;
        FragColor += (Diffuse + Specular) * lights[i].strength * attenuation;
    }
}