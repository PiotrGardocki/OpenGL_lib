#pragma once
#include <glm/glm.hpp>
#include <memory>
#include <vector>
#include <string>
#include "VertexBuffer.hpp"
#include "IndexBuffer.hpp"
#include "VertexArray.hpp"

bool loadOBJ(const char *filename,
             std::vector<glm::vec3> &out_coords,
             std::vector<glm::vec2> &out_uvs,
             std::vector<glm::vec3> &out_normals);

class Mesh {
public:
    Mesh(const std::string &objfile);
    Mesh(const std::vector<GLfloat> &pointsBuffer,
         const std::vector<GLfloat> &UVBuffer);
    Mesh(const std::vector<GLfloat> &pointsBuffer,
         const std::vector<GLuint> &indicesBuffer);
    Mesh(const std::vector<GLfloat> &pointsBuffer,
         const std::vector<GLfloat> &UVBuffer,
         const std::vector<GLuint> &indicesBuffer);
    Mesh(const float *buffer, unsigned count);
    Mesh(const Mesh&) = delete;
    Mesh(Mesh&&) = default;

    Mesh& operator=(const Mesh&) = delete;
    Mesh& operator=(Mesh&&) = default;

    void draw() const;

private:
    VertexArray vao;
    std::unique_ptr<VertexBuffer> points;
    std::unique_ptr<VertexBuffer> normals;
    std::unique_ptr<VertexBuffer> uvs;
    std::unique_ptr<IndexBuffer> indices;
    GLsizei verticesCount;
};
