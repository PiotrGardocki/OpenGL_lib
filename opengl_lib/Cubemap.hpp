#pragma once
#include <GL/glew.h>

class Cubemap
{
public:
    Cubemap(const Cubemap&) = delete;
    Cubemap(Cubemap &&other);

    Cubemap& operator=(const Cubemap&) = delete;
    Cubemap& operator=(Cubemap &&other);

    ~Cubemap();

    static Cubemap createDepthBuffer(int width, int height);

    void bind() const;
    void unbind() const;

    GLuint getID() const { return idCubemap; }

private:
    Cubemap();

private:
    GLuint idCubemap;
};
