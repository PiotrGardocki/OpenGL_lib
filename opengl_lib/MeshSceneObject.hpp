#pragma once
#include "SceneObject.hpp"
#include "Mesh.hpp"
#include "Material.hpp"

class MeshSceneObject : public SceneObject
{
public:
    MeshSceneObject(const Mesh &mesh, const Material &material);

private:
    void drawObject(ShaderProgram &shader, const glm::mat4 &parentModel) override;

private:
    const Mesh &mesh;
    const Material &material;
};
