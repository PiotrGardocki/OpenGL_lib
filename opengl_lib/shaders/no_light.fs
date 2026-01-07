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

    uint mode;
};

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform Material material;

void main()
{
    vec3 color;

    if ((material.mode & DIFFUSE_TEXTURE) > 0u)
        color = vec3(texture(material.diffuseTexture, TexCoords));
    else
        color = material.diffuseColor;

    FragColor = vec4(color, 1.0);
}
