#include "Material.hpp"

#define AMBIENT_TEXTURE (1 << 0)
#define DIFFUSE_TEXTURE (1 << 1)
#define SPECULAR_TEXTURE (1 << 2)

Material Material::makeTextureMaterial(const Texture *diffuseTexture, float shininess)
{
    auto material = Material();
    material.ambientTexture = diffuseTexture;
    material.diffuseTexture = diffuseTexture;
    material.specularColor = glm::vec3(0);
    material.shininess = shininess;
    material.mode = AMBIENT_TEXTURE | DIFFUSE_TEXTURE;

    return material;
}

Material Material::makeTextureMaterial(const Texture *diffuseTexture,
                                       const Texture *specularTexture,
                                       float shininess)
{
    auto material = Material();
    material.ambientTexture = diffuseTexture;
    material.diffuseTexture = diffuseTexture;
    material.specularTexture = specularTexture;
    material.shininess = shininess;
    material.mode = AMBIENT_TEXTURE | DIFFUSE_TEXTURE | SPECULAR_TEXTURE;

    return material;
}

Material Material::makeColorMaterial(const glm::vec3 &ambientColor,
                                     const glm::vec3 &diffuseColor,
                                     const glm::vec3 &specularColor,
                                     float shininess)
{
    auto material = Material();
    material.ambientColor = ambientColor;
    material.diffuseColor = diffuseColor;
    material.specularColor = specularColor;
    material.shininess = shininess;
    material.mode = 0;

    return material;
}

void Material::setInShader(ShaderProgram &shader,
                           const std::string &varName) const
{
    if (mode & AMBIENT_TEXTURE) {
        glActiveTexture(GL_TEXTURE0);
        ambientTexture->bind();
        shader.setUniform1i(varName + ".ambientTexture", 0);
    }
    else
        shader.setUniform3f(varName + ".ambientColor", ambientColor);

    if (mode & DIFFUSE_TEXTURE)
        shader.setUniform1i(varName + ".diffuseTexture", 0);
    else
        shader.setUniform3f(varName + ".diffuseColor", diffuseColor);

    if (mode & SPECULAR_TEXTURE) {
        glActiveTexture(GL_TEXTURE1);
        specularTexture->bind();
        shader.setUniform1i(varName + ".specularTexture", 1);
    }
    else
        shader.setUniform3f(varName + ".specularColor", specularColor);

    shader.setUniform1f(varName + ".shininess", shininess);
    shader.setUniform1ui(varName + ".mode", mode);
}
