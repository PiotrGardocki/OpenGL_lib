#include "InstancedMesh.hpp"
#include <glm/gtc/matrix_transform.hpp>

InstancedMesh::InstancedMesh(const std::string &objfile, std::vector<glm::mat4> matModels_)
    : matModels(std::move(matModels_))
{
    std::vector<glm::vec3> out_coords;
    std::vector<glm::vec2> out_uvs;
    std::vector<glm::vec3> out_normals;

    loadOBJ(objfile.c_str(), out_coords, out_uvs, out_normals);

    verticesCount = out_coords.size();
    assert(verticesCount == out_uvs.size());

    points = std::make_unique<VertexBuffer>(out_coords.data(),
                                            verticesCount * sizeof(glm::vec3));
    BufferLayout layout;
    layout.addElementGLfloat(3);
    vao.addBuffer(*points, layout);

    normals = std::make_unique<VertexBuffer>(out_normals.data(),
                                             verticesCount * sizeof(glm::vec3));
    layout = BufferLayout();
    layout.addElementGLfloat(3);
    vao.addBuffer(*normals, layout);

    uvs = std::make_unique<VertexBuffer>(out_uvs.data(),
                                         verticesCount * sizeof(glm::vec2));
    layout = BufferLayout();
    layout.addElementGLfloat(2);
    vao.addBuffer(*uvs, layout);

    size_t start_index = vao.getAttributesCount();
    instances = std::make_unique<VertexBuffer>(matModels.data(),
                                               matModels.size() * sizeof(glm::mat4));
    layout = BufferLayout();
    layout.addElementGLfloat(4);
    layout.addElementGLfloat(4);
    layout.addElementGLfloat(4);
    layout.addElementGLfloat(4);
    vao.addBuffer(*instances, layout);

    glVertexAttribDivisor(start_index, 1);
    glVertexAttribDivisor(start_index + 1, 1);
    glVertexAttribDivisor(start_index + 2, 1);
    glVertexAttribDivisor(start_index + 3, 1);

    vao.unbind();
}

static float randomFloat(float min = -1.0f, float max = 1.0f)
{
    const float range = max - min;
    return ((float)rand()/(float)(RAND_MAX)) * range + min;
}

InstancedMesh InstancedMesh::generateRandomInstances(const std::string &objfile,
                                                     unsigned count)
{
    std::vector<glm::mat4> matModels;
    matModels.resize(count);

    for (unsigned i = 0; i < count; i++) {
        matModels[i] = glm::translate(glm::mat4(1),
                                      glm::vec3(randomFloat(-50, 50),
                                                randomFloat(-50, 50),
                                                randomFloat(-50, 50)));
        matModels[i] = glm::scale(matModels[i], glm::vec3(2));
    }

    auto instanced = InstancedMesh(objfile, std::move(matModels));

    return instanced;
}

void InstancedMesh::draw() const
{
    vao.bind();
    glDrawArraysInstanced(GL_TRIANGLES, 0, verticesCount, matModels.size());
}
