#pragma once
#include <GL/glew.h>
#include <array>
#include "ShaderProgram.hpp"
#include "VertexBuffer.hpp"
#include "IndexBuffer.hpp"
#include "VertexArray.hpp"

#define SKY_BOX_TEXTURES_NUM 6

struct SkyBoxTexture {
    void *buffer;
    int width;
    int height;
};

class SkyBox {
public:
    SkyBox(const std::array<SkyBoxTexture, SKY_BOX_TEXTURES_NUM> &textures);
    SkyBox(const SkyBox&) = delete;
    SkyBox(SkyBox &&other);

    SkyBox& operator=(const SkyBox&) = delete;
    SkyBox& operator=(SkyBox &&other);

    ~SkyBox();

    void bind() { glActiveTexture(GL_TEXTURE4); glBindTexture(GL_TEXTURE_CUBE_MAP, idCubeMap); };
    void draw(ShaderProgram &shader) const;

private:
    GLuint idCubeMap;
    VertexBuffer vbo;
    IndexBuffer ibo;
    VertexArray vao;
};

SkyBox loadSkyBox(const std::string &directory);
