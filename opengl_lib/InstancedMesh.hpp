#pragma once
#include <glm/glm.hpp>
#include <vector>
#include "Mesh.hpp"

class InstancedMesh
{
public:
    InstancedMesh(const std::string &objfile, std::vector<glm::mat4> matModels_);
    InstancedMesh(const InstancedMesh&) = delete;
    InstancedMesh(InstancedMesh&&) = default;

    InstancedMesh& operator=(const InstancedMesh&) = delete;
    InstancedMesh& operator=(InstancedMesh&&) = default;

    static InstancedMesh generateRandomInstances(const std::string &objfile,
                                                 unsigned count = 100);

    void draw() const;

private:
    std::vector<glm::mat4> matModels;
    VertexArray vao;
    std::unique_ptr<VertexBuffer> points;
    std::unique_ptr<VertexBuffer> uvs;
    std::unique_ptr<VertexBuffer> normals;
    std::unique_ptr<VertexBuffer> instances;
    GLsizei verticesCount;
};
