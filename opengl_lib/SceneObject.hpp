#pragma once
#include <glm/glm.hpp>
#include "Transformable.hpp"
#include "ShaderProgram.hpp"
#include <vector>

class SceneObject : public Transformable
{
public:
    void draw(ShaderProgram &shader, const glm::mat4 &parentModel = glm::mat4(1));

    void addChild(SceneObject *child);

private:
    virtual void drawObject(ShaderProgram &shader, const glm::mat4 &parentModel) {}

private:
    std::vector<SceneObject*> children;
};
