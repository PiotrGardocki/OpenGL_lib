#include "Framebuffer.hpp"
#include <iostream>

Framebuffer::Framebuffer(const Texture &colorTexture,
                         const Renderbuffer &depthBuffer)
{
    glGenFramebuffers(1, &idFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, idFBO);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                           colorTexture.getID(), 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                              GL_RENDERBUFFER, depthBuffer.getID());

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER Framebuffer is not complete!" << std::endl;

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

Framebuffer::Framebuffer(const Texture &depthMap)
{
    glGenFramebuffers(1, &idFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, idFBO);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D,
                           depthMap.getID(), 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER Framebuffer is not complete!" << std::endl;

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

Framebuffer::Framebuffer(const Cubemap &depthMap)
{
    glGenFramebuffers(1, &idFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, idFBO);

    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, depthMap.getID(), 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER Framebuffer is not complete!" << std::endl;

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

Framebuffer::Framebuffer(Framebuffer &&other)
    : idFBO(other.idFBO)
{
    other.idFBO = 0;
}

Framebuffer &Framebuffer::operator=(Framebuffer &&other)
{
    if (this != &other) {
        idFBO = other.idFBO;
        other.idFBO = 0;
    }

    return *this;
}

Framebuffer::~Framebuffer()
{
    if (idFBO)
        glDeleteFramebuffers(1, &idFBO);
}

void Framebuffer::bind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, idFBO);
}

void Framebuffer::unbind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
