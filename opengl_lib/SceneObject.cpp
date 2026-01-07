#include "SceneObject.hpp"

void SceneObject::draw(ShaderProgram &shader, const glm::mat4 &parentModel)
{
    drawObject(shader, parentModel);

    for (auto child: children)
        child->draw(shader, parentModel * getModelMatrix());
}

void SceneObject::addChild(SceneObject *child)
{
    children.push_back(child);
}
