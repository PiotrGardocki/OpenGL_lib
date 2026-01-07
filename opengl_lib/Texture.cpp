#include "Texture.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

Texture::Texture(const void *buffer, int width, int height, int internalFormat,
                 unsigned format, unsigned type)
{
    glGenTextures(1, &idTexture);
    glBindTexture(GL_TEXTURE_2D, idTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format,
                 type, buffer);
}

Texture::Texture(Texture &&other)
    : idTexture(other.idTexture)
{
    other.idTexture = 0;
}

Texture& Texture::operator=(Texture &&other)
{
    if (this != &other) {
        idTexture = other.idTexture;
        other.idTexture = 0;
    }

    return *this;
}

Texture::~Texture()
{
    if (idTexture)
        glDeleteTextures(1, &idTexture);
}

Texture Texture::loadTextureFromFile(const std::string &filepath)
{
    int tex_width, tex_height, tex_n;
    void *tex_data;

    stbi_set_flip_vertically_on_load_thread(true);
    tex_data = stbi_load(filepath.c_str(), &tex_width, &tex_height, &tex_n, 0);
    if (tex_data == NULL) {
        printf("Image cannot be loaded!\n");
        exit(1);
    }

    unsigned mode;

    switch (tex_n)
    {
    case 3:
        mode = GL_RGB;
        break;
    case 4:
        mode = GL_RGBA;
        break;
    default:
        printf("Image cannot be loaded, wrong channels count!\n");
        exit(1);
        break;
    }

    auto texture = Texture(tex_data, tex_width, tex_height, mode, mode,
                           GL_UNSIGNED_BYTE);
    stbi_image_free(tex_data);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    return texture;
}

Texture Texture::createColorBuffer(int width, int height)
{
    auto texture = Texture(NULL, width, height, GL_RGB, GL_RGB,
                           GL_UNSIGNED_BYTE);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    return texture;
}

Texture Texture::createDepthBuffer(int width, int height)
{
    auto texture = Texture(NULL, width, height, GL_DEPTH_COMPONENT,
                           GL_DEPTH_COMPONENT, GL_FLOAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = {1, 1, 1, 1};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    return texture;
}

void Texture::bind() const
{
    glBindTexture(GL_TEXTURE_2D, idTexture);
}

void Texture::unbind() const
{
    glBindTexture(GL_TEXTURE_2D, 0);
}
