#pragma once
#include <glm/glm.hpp>
#include "ShaderProgram.hpp"

class PointLight {
public:
    PointLight(const glm::vec3 &position, const glm::vec3 &ambient,
               const glm::vec3 &diffuse, const glm::vec3 &specular,
               float constant, float linear, float quadratic);

    void setInShader(ShaderProgram &shader,
                     const std::string &varName) const;

public:
    glm::vec3 position;

    float constant;
    float linear;
    float quadratic;

    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;

    bool enabled = true;
};
