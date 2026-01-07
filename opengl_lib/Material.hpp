#pragma once
#include <glm/glm.hpp>
#include "Texture.hpp"
#include "ShaderProgram.hpp"

class Material {
public:
    static Material makeTextureMaterial(const Texture *diffuseTexture,
                                        float shininess);
    static Material makeTextureMaterial(const Texture *diffuseTexture,
                                        const Texture *specularTexture,
                                        float shininess);
    static Material makeColorMaterial(const glm::vec3 &ambientColor,
                                      const glm::vec3 &diffuseColor,
                                      const glm::vec3 &specularColor,
                                      float shininess);

    void setInShader(ShaderProgram &shader,
                     const std::string &varName) const;

private:
    Material() = default;

private:
    const Texture *ambientTexture;
    glm::vec3 ambientColor;
    const Texture *diffuseTexture;
    glm::vec3 diffuseColor;
    const Texture *specularTexture;
    glm::vec3 specularColor;

    float shininess;

    unsigned mode;
};
