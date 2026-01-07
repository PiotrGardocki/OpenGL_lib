#include "MeshSceneObject.hpp"
#include <glm/gtc/matrix_transform.hpp>

MeshSceneObject::MeshSceneObject(const Mesh &mesh, const Material &material)
    : mesh(mesh), material(material)
{
}

void MeshSceneObject::drawObject(ShaderProgram &shader, const glm::mat4 &parentModel)
{
    shader.setUniformMatrix4fv("model", parentModel * getModelMatrix());
    material.setInShader(shader, "material");
    mesh.draw();
}
