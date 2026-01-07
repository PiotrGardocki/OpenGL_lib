#pragma once
#include <GL/glew.h>

class Renderbuffer
{
public:
    Renderbuffer(int width, int height, unsigned internalFormat);
    Renderbuffer(const Renderbuffer&) = delete;
    Renderbuffer(Renderbuffer &&other);

    Renderbuffer& operator=(const Renderbuffer&) = delete;
    Renderbuffer& operator=(Renderbuffer &&other);

    ~Renderbuffer();

    static Renderbuffer createDepthBuffer(int width, int height);

    GLuint getID() const { return idRBO; }

private:
    GLuint idRBO;
};
