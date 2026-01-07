#include "IndexBuffer.hpp"

IndexBuffer::IndexBuffer(const void *buffer, unsigned size)
{
    glGenBuffers(1, &idVBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, idVBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, buffer, GL_STATIC_DRAW);
}

IndexBuffer::IndexBuffer(const std::vector<GLuint> &buffer)
    : IndexBuffer(buffer.data(), sizeof(GLuint) * buffer.size())
{}

IndexBuffer::IndexBuffer(IndexBuffer &&other)
    : idVBO(other.idVBO)
{
    other.idVBO = 0;
}

IndexBuffer& IndexBuffer::operator=(IndexBuffer &&other)
{
    if (this != &other) {
        idVBO = other.idVBO;
        other.idVBO = 0;
    }

    return *this;
}

IndexBuffer::~IndexBuffer()
{
    if (idVBO)
        glDeleteBuffers(1, &idVBO);
}

void IndexBuffer::bind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, idVBO);
}

void IndexBuffer::unbind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
