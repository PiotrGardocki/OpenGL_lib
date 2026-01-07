#include "Cubemap.hpp"

Cubemap::Cubemap()
{
    glGenTextures(1, &idCubemap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, idCubemap);
}

Cubemap::Cubemap(Cubemap &&other)
    : idCubemap(other.idCubemap)
{
    other.idCubemap = 0;
}

Cubemap& Cubemap::operator=(Cubemap &&other)
{
    if (this != &other) {
        idCubemap = other.idCubemap;
        other.idCubemap = 0;
    }

    return *this;
}

Cubemap::~Cubemap()
{
    if (idCubemap)
        glDeleteTextures(1, &idCubemap);
}

Cubemap Cubemap::createDepthBuffer(int width, int height)
{
    auto cubemap = Cubemap();

    for (int i = 0; i < 6; i++)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT,
                     width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, 0);

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);  

    return cubemap;
}

void Cubemap::bind() const
{
    glBindTexture(GL_TEXTURE_CUBE_MAP, idCubemap);
}

void Cubemap::unbind() const
{
    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
}
