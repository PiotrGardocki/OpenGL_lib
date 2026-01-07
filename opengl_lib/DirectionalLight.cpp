#include "DirectionalLight.hpp"

DirectionalLight::DirectionalLight(const glm::vec3 &direction,
                                   const glm::vec3 &ambient,
                                   const glm::vec3 &diffuse,
                                   const glm::vec3 &specular)
    : direction(direction), ambient(ambient), diffuse(diffuse), specular(specular)
{
}

void DirectionalLight::setInShader(ShaderProgram &shader,
                                   const std::string &varName) const
{
    shader.setUniform1i(varName + ".enabled", enabled);
    if (!enabled)
        return;

    shader.setUniform3f(varName + ".direction", direction);
    shader.setUniform3f(varName + ".ambient", ambient);
    shader.setUniform3f(varName + ".diffuse", diffuse);
    shader.setUniform3f(varName + ".specular", specular);
}
