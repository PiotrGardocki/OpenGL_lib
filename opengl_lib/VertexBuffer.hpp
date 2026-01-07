#pragma once
#include <GL/glew.h>
#include <vector>

class VertexBuffer {
public:
    VertexBuffer(const void *buffer, unsigned size);
    VertexBuffer(const std::vector<GLfloat> &buffer);
    VertexBuffer(const VertexBuffer&) = delete;
    VertexBuffer(VertexBuffer &&other);

    VertexBuffer& operator=(const VertexBuffer&) = delete;
    VertexBuffer& operator=(VertexBuffer &&other);

    ~VertexBuffer();

    void bind() const;
    void unbind() const;

private:
    GLuint idVBO;
};
