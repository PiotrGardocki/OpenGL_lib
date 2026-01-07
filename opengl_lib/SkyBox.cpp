#include "SkyBox.hpp"
#include "stb_image.h"

SkyBox::SkyBox(const std::array<SkyBoxTexture, SKY_BOX_TEXTURES_NUM> &textures)
    : vbo({ 1.0f,  1.0f,  1.0f,
           -1.0f,  1.0f,  1.0f,
           -1.0f, -1.0f,  1.0f,
            1.0f, -1.0f,  1.0f,
            1.0f,  1.0f, -1.0f,
           -1.0f,  1.0f, -1.0f,
           -1.0f, -1.0f, -1.0f,
            1.0f, -1.0f, -1.0f}),
    ibo({5, 0, 1, 5, 4, 0, 2, 0, 3, 2, 1, 0,
         7, 0, 4, 7, 3, 0, 3, 6, 2, 3, 7, 6,
         1, 2, 6, 1, 6, 5, 4, 5, 6, 4, 6, 7})
{
    glGenTextures(1, &idCubeMap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, idCubeMap);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    const GLenum targets[SKY_BOX_TEXTURES_NUM] = {
        GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X,
        GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y,
        GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z
    };

    for (int i = 0; i < SKY_BOX_TEXTURES_NUM; i++) {
        glTexImage2D(targets[i], 0, GL_RGB, textures[i].width,
                     textures[i].height, 0, GL_RGB, GL_UNSIGNED_BYTE,
                     textures[i].buffer);
    }

    BufferLayout layout;
    layout.addElementGLfloat(3);
    vao.addBuffer(vbo, layout);
    ibo.bind();
    vao.unbind();
}

SkyBox::SkyBox(SkyBox &&other)
    : idCubeMap(other.idCubeMap), vbo(std::move(other.vbo)),
    ibo(std::move(other.ibo)), vao(std::move(other.vao))
{
    other.idCubeMap = 0;
}

SkyBox& SkyBox::operator=(SkyBox &&other)
{
    if (this != &other) {
        idCubeMap = other.idCubeMap;
        other.idCubeMap = 0;

        vbo = std::move(other.vbo);
        ibo = std::move(other.ibo);
        vao = std::move(other.vao);
    }

    return *this;
}

SkyBox::~SkyBox()
{
    if (idCubeMap)
        glDeleteTextures(1, &idCubeMap);
}

void SkyBox::draw(ShaderProgram &shader) const
{
    glActiveTexture(GL_TEXTURE4);
    glBindTexture(GL_TEXTURE_CUBE_MAP, idCubeMap);
    shader.setUniform1i("tex_skybox", 4);

    vao.bind();
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, NULL);
}

SkyBox loadSkyBox(const std::string &directory)
{
    std::array<SkyBoxTexture, SKY_BOX_TEXTURES_NUM> textures;

    const std::string files[6] = {
        "posx.jpg", "negx.jpg", "posy.jpg", "negy.jpg", "posz.jpg", "negz.jpg"
    };

    stbi_set_flip_vertically_on_load_thread(false);

    for (int i = 0; i < SKY_BOX_TEXTURES_NUM; i++) {
        std::string file = directory + "\\" + files[i];
        SkyBoxTexture &texture = textures[i];
        int n;

        texture.buffer = stbi_load(file.c_str(), &texture.width,
                                   &texture.height, &n, 3);
    }

    auto skyBox = SkyBox(textures);

    for (int i = 0; i < SKY_BOX_TEXTURES_NUM; i++)
        stbi_image_free(textures[i].buffer);

    return skyBox;
}
