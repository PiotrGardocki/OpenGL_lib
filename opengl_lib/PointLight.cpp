#include "PointLight.hpp"

PointLight::PointLight(const glm::vec3 &position, const glm::vec3 &ambient,
                       const glm::vec3 &diffuse, const glm::vec3 &specular,
                       float constant, float linear, float quadratic)
    : position(position), ambient(ambient), diffuse(diffuse), specular(specular),
    constant(constant), linear(linear), quadratic(quadratic)
{
}

void PointLight::setInShader(ShaderProgram &shader,
                             const std::string &varName) const
{
    shader.setUniform1i(varName + ".enabled", enabled);
    if (!enabled)
        return;

    shader.setUniform3f(varName + ".position", position);
    shader.setUniform3f(varName + ".ambient", ambient);
    shader.setUniform3f(varName + ".diffuse", diffuse);
    shader.setUniform3f(varName + ".specular", specular);

    shader.setUniform1f(varName + ".constant", constant);
    shader.setUniform1f(varName + ".linear", linear);
    shader.setUniform1f(varName + ".quadratic", quadratic);
}
