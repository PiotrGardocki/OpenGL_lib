#include "Renderbuffer.hpp"

Renderbuffer::Renderbuffer(int width, int height, unsigned internalFormat)
{
    glGenRenderbuffers(1, &idRBO);
    glBindRenderbuffer(GL_RENDERBUFFER, idRBO);
    glRenderbufferStorage(GL_RENDERBUFFER, internalFormat, width, height);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
}

Renderbuffer::Renderbuffer(Renderbuffer &&other)
    : idRBO(other.idRBO)
{
    other.idRBO = 0;
}

Renderbuffer &Renderbuffer::operator=(Renderbuffer &&other)
{
    if (this != &other) {
        idRBO = other.idRBO;
        other.idRBO = 0;
    }

    return *this;
}

Renderbuffer::~Renderbuffer()
{
    if (idRBO)
        glDeleteRenderbuffers(1, &idRBO);
}

Renderbuffer Renderbuffer::createDepthBuffer(int width, int height)
{
    return Renderbuffer(width, height, GL_DEPTH_COMPONENT);
}
