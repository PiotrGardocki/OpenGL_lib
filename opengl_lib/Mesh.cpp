#include "Mesh.hpp"
#include <sstream>
#include <fstream>
#include <iostream>
#include <algorithm>

bool loadOBJ(const char *filename,
             std::vector<glm::vec3> &out_coords,
             std::vector<glm::vec2> &out_uvs,
             std::vector<glm::vec3> &out_normals)
{
    std::vector<unsigned> indices_v, indices_uv, indices_vn;

    std::vector<glm::vec3> uniq_vertices;
    std::vector<glm::vec2> uniq_uvs;
    std::vector<glm::vec3> uniq_normals;
    unsigned numberTriangles = 0;

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Can't open the file." << std::endl;
        return false;
    }

    uniq_vertices.push_back(glm::vec3(0.0, 0.0, 0.0));
    uniq_uvs.push_back(glm::vec2(0.0, 0.0));
    uniq_normals.push_back(glm::vec3(0.0, 0.0, 0.0));

    std::string file_line, type;
    while (std::getline(file, file_line)) {
        if (file_line.empty()) continue;

        std::istringstream strLine(file_line);
        strLine >> type;

        if (type == "vt") {
            float u, v;
            strLine >> u >> v;
            uniq_uvs.push_back(glm::vec2(u, v));
        }
        else if (type == "vn") {
            float x, y, z;
            strLine >> x >> y >> z;
            uniq_normals.push_back(glm::vec3(x, y, z));
        }
        else if (type == "v") {
            float x, y, z;
            strLine >> x >> y >> z;
            uniq_vertices.push_back(glm::vec3(x, y, z));
        }
        else if (type == "f") {
            char slash = '/';
            int format_face = std::count(file_line.begin(), file_line.end(), slash);

            unsigned idx_v[3];
            unsigned idx_uv[3];
            unsigned idx_vn[3];

            // Format: v/uv/vn v/uv/vn v/uv/vn
            if (format_face == 6) {
                // Format: v//vn v//vn v//vn
                if (file_line.find("//") != std::string::npos) {
                    for (int i = 0; i < 3; i++) {
                        strLine >> idx_v[i];
                        strLine.ignore(1);
                        idx_uv[i] = 0;
                        strLine.ignore(1);
                        strLine >> idx_vn[i];
                    }
                }
                else {
                    for (int i = 0; i < 3; i++) {
                        strLine >> idx_v[i];
                        strLine.ignore(1);
                        strLine >> idx_uv[i];
                        strLine.ignore(1);
                        strLine >> idx_vn[i];
                    }
                }
            }
            // Format: v/uv v/uv v/uv
            else if (format_face == 3) {
                for (int i = 0; i < 3; i++) {
                    strLine >> idx_v[i];
                    strLine.ignore(1);
                    strLine >> idx_uv[i];
                    idx_vn[i] = 0;
                }
            }
            // Format: v v v
            else if (format_face == 0) {
                for (int i = 0; i < 3; i++)
                {
                    strLine >> idx_v[i];
                    idx_uv[i] = 0;
                    idx_vn[i] = 0;
                }
            }
            else {
                printf("Not supported format! Did you triangulate the object?\n");
                return false;
            }

            indices_v.push_back(idx_v[0]);
            indices_v.push_back(idx_v[1]);
            indices_v.push_back(idx_v[2]);
            indices_uv.push_back(idx_uv[0]);
            indices_uv.push_back(idx_uv[1]);
            indices_uv.push_back(idx_uv[2]);
            indices_vn.push_back(idx_vn[0]);
            indices_vn.push_back(idx_vn[1]);
            indices_vn.push_back(idx_vn[2]);

            numberTriangles++;
        }
    }

    for (unsigned i = 0; i < numberTriangles * 3; i++) {
        glm::vec3 vertex = uniq_vertices[indices_v[i]];
        glm::vec2 uv = uniq_uvs[indices_uv[i]];
        glm::vec3 normal = uniq_normals[indices_vn[i]];

        out_coords.push_back(vertex);
        out_uvs.push_back(uv);
        out_normals.push_back(normal);
    }

    return true;
}

Mesh::Mesh(const std::string &objfile)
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
}

Mesh::Mesh(const std::vector<GLfloat> &pointsBuffer,
           const std::vector<GLfloat> &UVBuffer)
{
    size_t verticesSize = pointsBuffer.size();
    size_t uvSize = UVBuffer.size();

    assert(verticesSize % 3 == 0);
    assert(uvSize % 2 == 0);
    assert(verticesSize / 3 == uvSize / 2);

    verticesCount = verticesSize / 3;

    points = std::make_unique<VertexBuffer>(pointsBuffer);
    BufferLayout layout;
    layout.addElementGLfloat(3);
    vao.addBuffer(*points, layout);

    uvs = std::make_unique<VertexBuffer>(UVBuffer);
    layout = BufferLayout();
    layout.addElementGLfloat(2);
    vao.addBuffer(*uvs, layout);
}

Mesh::Mesh(const std::vector<GLfloat> &pointsBuffer,
           const std::vector<GLuint> &indicesBuffer)
{
    size_t verticesSize = pointsBuffer.size();
    size_t indicesSize = indicesBuffer.size();

    assert(verticesSize % 3 == 0);
    assert(indicesSize % 3 == 0);

    verticesCount = indicesSize / 3;

    points = std::make_unique<VertexBuffer>(pointsBuffer);
    BufferLayout layout;
    layout.addElementGLfloat(3);
    vao.addBuffer(*points, layout);

    vao.bind();
    indices = std::make_unique<IndexBuffer>(indicesBuffer);
}

Mesh::Mesh(const std::vector<GLfloat> &pointsBuffer,
           const std::vector<GLfloat> &UVBuffer,
           const std::vector<GLuint> &indicesBuffer)
{
    size_t verticesSize = pointsBuffer.size();
    size_t indicesSize = indicesBuffer.size();
    size_t uvSize = UVBuffer.size();

    assert(verticesSize % 3 == 0);
    assert(indicesSize % 3 == 0);
    assert(uvSize % 2 == 0);
    assert(verticesSize / 3 == uvSize / 2);

    verticesCount = indicesSize / 3;

    points = std::make_unique<VertexBuffer>(pointsBuffer);
    BufferLayout layout;
    layout.addElementGLfloat(3);
    vao.addBuffer(*points, layout);

    vao.bind();
    indices = std::make_unique<IndexBuffer>(indicesBuffer);

    uvs = std::make_unique<VertexBuffer>(UVBuffer);
    layout = BufferLayout();
    layout.addElementGLfloat(2);
    vao.addBuffer(*uvs, layout);
}

Mesh::Mesh(const float *buffer, unsigned count)
{
    verticesCount = count;
    points = std::make_unique<VertexBuffer>(buffer, count * sizeof(float));
    BufferLayout layout;
    layout.addElementGLfloat(3);
    layout.addElementGLfloat(3);
    layout.addElementGLfloat(2);
    vao.addBuffer(*points, layout);
}

void Mesh::draw() const
{
    vao.bind();

    if (indices)
        glDrawElements(GL_TRIANGLES, verticesCount * 3, GL_UNSIGNED_INT, nullptr);
    else
        glDrawArrays(GL_TRIANGLES, 0, verticesCount);
}
