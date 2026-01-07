#pragma once
#include <glm/glm.hpp>
#include "ShaderProgram.hpp"

class DirectionalLight {
public:
    DirectionalLight(const glm::vec3 &direction, const glm::vec3 &ambient,
                     const glm::vec3 &diffuse, const glm::vec3 &specular);

    void setInShader(ShaderProgram &shader, const std::string &varName) const;

public:
    glm::vec3 direction;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;

    bool enabled = true;
};
