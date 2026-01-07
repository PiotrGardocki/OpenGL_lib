#pragma once
#include <GL/glew.h>
#include "Renderbuffer.hpp"
#include "Texture.hpp"
#include "Cubemap.hpp"

class Framebuffer
{
public:
    Framebuffer(const Texture &colorTexture, const Renderbuffer &depthBuffer);
    Framebuffer(const Texture &depthMap);
    Framebuffer(const Cubemap &depthMap);
    Framebuffer(const Framebuffer&) = delete;
    Framebuffer(Framebuffer &&other);

    Framebuffer& operator=(const Framebuffer&) = delete;
    Framebuffer& operator=(Framebuffer &&other);

    ~Framebuffer();

    void bind() const;
    void unbind() const;

private:
    GLuint idFBO;
};
