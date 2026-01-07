#pragma once
#include <GL/glew.h>
#include <string>

class Texture
{
public:
    Texture(const void *buffer, int width, int height, int internalFormat,
            unsigned format, unsigned type);
    Texture(const Texture&) = delete;
    Texture(Texture &&other);

    Texture& operator=(const Texture&) = delete;
    Texture& operator=(Texture &&other);

    ~Texture();

    static Texture loadTextureFromFile(const std::string &filepath);
    static Texture createColorBuffer(int width, int height);
    static Texture createDepthBuffer(int width, int height);

    void bind() const;
    void unbind() const;

    GLuint getID() const { return idTexture; }

private:
    GLuint idTexture;
};
