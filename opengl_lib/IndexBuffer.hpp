#pragma once
#include <GL/glew.h>
#include <vector>

class IndexBuffer {
public:
    IndexBuffer(const void *buffer, unsigned size);
    IndexBuffer(const std::vector<GLuint> &buffer);
    IndexBuffer(const IndexBuffer&) = delete;
    IndexBuffer(IndexBuffer &&other);

    IndexBuffer& operator=(const IndexBuffer&) = delete;
    IndexBuffer& operator=(IndexBuffer &&other);

    ~IndexBuffer();

    void bind() const;
    void unbind() const;

private:
    GLuint idVBO;
};
