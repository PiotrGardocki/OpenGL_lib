#version 330 core

out vec4 FragColor;

#define AMBIENT_TEXTURE (1u << 0)
#define DIFFUSE_TEXTURE (1u << 1)
#define SPECULAR_TEXTURE (1u << 2)

struct Material {
    sampler2D ambientTexture;
    vec3 ambientColor;
    sampler2D diffuseTexture;
    vec3 diffuseColor;
    sampler2D specularTexture;
    vec3 specularColor;

    float shininess;
    float normalLight;
    float reflectedLight;
    float refractedLight;

    uint mode;
};

struct DirLight {
    vec3 direction;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    sampler2D shadowMap;

    int enabled;
};

struct PointLight {
    vec3 position;

    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    samplerCube shadowMap;

    int enabled;
};

#define MAX_LIGHTS_COUNT 10

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec4 FragPosLight;

uniform int blinn_phong = 0;
uniform vec3 viewPos = vec3(0);
uniform Material material;
uniform float farPlane;

uniform samplerCube texSkybox;

uniform uint dirLightsCount = 0u;
uniform DirLight dirLights[MAX_LIGHTS_COUNT];

uniform uint pointLightsCount = 0u;
uniform PointLight pointLights[MAX_LIGHTS_COUNT];

vec3 calcDirLight(DirLight light, vec3 normal, vec3 viewDir);
vec3 calcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir);
float calculateDirShadow(DirLight light, vec4 fragPosLight, vec3 lightDirection, vec3 normal);
float calculatePointShadow(PointLight light, vec3 fragPos);

void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 result = vec3(0);

    for (uint i = 0u; i < dirLightsCount; i++)
        if (dirLights[i].enabled == 1)
            result += calcDirLight(dirLights[i], norm, viewDir);
    for (uint i = 0u; i < pointLightsCount; i++)
        if (pointLights[i].enabled == 1)
            result += calcPointLight(pointLights[i], norm, FragPos, viewDir);

    FragColor = vec4(result, 1.0);

    // // Reflection
    // vec3 D = normalize(FragPos - viewPos);
    // vec3 Refl = reflect(D, norm);
    // vec4 ReflColor = texture(texSkybox, Refl);

    // // Refraction
    // float R_Coeff = 1.0 / 1.52;
    // vec3 Refr = refract(D, norm, R_Coeff);
    // vec4 RefrColor = texture(texSkybox, Refr);

    // FragColor = vec4(result, 1.0) * material.normalLight +
    //             ReflColor * material.reflectedLight +
    //             RefrColor * material.refractedLight;
}

vec3 calcDirLight(DirLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(-light.direction);

    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);

    // specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec;

    if (blinn_phong == 1)
        spec = pow(max(dot(normalize(viewDir + lightDir), normal), 0.0), material.shininess);
    else
        spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    vec3 ambient, diffuse, specular;

    // combine results
    if ((material.mode & AMBIENT_TEXTURE) > 0u)
        ambient = light.ambient * vec3(texture(material.ambientTexture, TexCoords));
    else
        ambient = light.ambient * material.ambientColor;

    if ((material.mode & DIFFUSE_TEXTURE) > 0u)
        diffuse = light.diffuse * diff * vec3(texture(material.diffuseTexture, TexCoords));
    else
        diffuse = light.diffuse * diff * material.diffuseColor;

    if ((material.mode & SPECULAR_TEXTURE) > 0u)
        specular = light.specular * spec * vec3(texture(material.specularTexture, TexCoords));
    else
        specular = light.specular * spec * material.specularColor;

    float shadow = calculateDirShadow(light, FragPosLight, lightDir, normal);

    return (ambient + (diffuse + specular) * (1.0 - shadow));
}

vec3 calcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);

    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);

    // specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec;

    if (blinn_phong == 1)
        spec = pow(max(dot(normalize(viewDir + lightDir), normal), 0.0), material.shininess);
    else
        spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    // attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant +
                               light.linear * distance +
                               light.quadratic * (distance * distance));

    vec3 ambient, diffuse, specular;

    // combine results
    if ((material.mode & AMBIENT_TEXTURE) > 0u)
        ambient = light.ambient * vec3(texture(material.ambientTexture, TexCoords));
    else
        ambient = light.ambient * material.ambientColor;

    if ((material.mode & DIFFUSE_TEXTURE) > 0u)
        diffuse = light.diffuse * diff * vec3(texture(material.diffuseTexture, TexCoords));
    else
        diffuse = light.diffuse * diff * material.diffuseColor;

    if ((material.mode & SPECULAR_TEXTURE) > 0u)
        specular = light.specular * spec * vec3(texture(material.specularTexture, TexCoords));
    else
        specular = light.specular * spec * material.specularColor;

    ambient *= attenuation;
    diffuse *= attenuation;
    specular *= attenuation;

    float shadow = calculatePointShadow(light, fragPos);

    return (ambient + (diffuse + specular) * (1.0 - shadow));
}

float calculateDirShadow(DirLight light, vec4 fragPosLight, vec3 lightDir, vec3 normal)
{
    vec3 projCoords = fragPosLight.xyz / fragPosLight.w;

    projCoords = projCoords * 0.5 + 0.5;

    float closestDepth = texture(light.shadowMap, projCoords.xy).r;

    float currentDepth = projCoords.z;

    float bias = max(0.05 * (1.0 - dot(normal, lightDir)), 0.005);

    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(light.shadowMap, 0);
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            float pcfDepth = texture(light.shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
        }
    }

    shadow /= 9.0;

    if (projCoords.z > 1.0)
        shadow = 0.0;

    return shadow;
}

float calculatePointShadow(PointLight light, vec3 fragPos)
{
    vec3 fragToLight = fragPos - light.position;
    float currentDepth = length(fragToLight);

    vec3 gridSamplingDisk[20] = vec3[] (
        vec3(1, 1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1, 1,  1),
        vec3(1, 1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1, 1, -1),
        vec3(1, 1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1, 1,  0),
        vec3(1, 0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1, 0, -1),
        vec3(0, 1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0, 1, -1)
    );

    float shadow = 0.0;
    float bias = 0.15;
    int samples = 20;
    float viewDistance = length(viewPos - fragPos);
    float diskRadius = (1.0 + (viewDistance / farPlane)) / 25.0;
    for (int i = 0; i < samples; i++) {
        float closestDepth = texture(light.shadowMap, fragToLight + gridSamplingDisk[i] * diskRadius).r;
        closestDepth *= farPlane;

        if (currentDepth - bias > closestDepth)
            shadow += 1.0;
    }
    shadow /= float(samples);

    return shadow;
}
