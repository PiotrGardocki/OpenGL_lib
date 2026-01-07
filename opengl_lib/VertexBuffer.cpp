#include "VertexBuffer.hpp"

VertexBuffer::VertexBuffer(const void *buffer, unsigned size)
{
    glGenBuffers(1, &idVBO);
    glBindBuffer(GL_ARRAY_BUFFER, idVBO);
    glBufferData(GL_ARRAY_BUFFER, size, buffer, GL_STATIC_DRAW);
}

VertexBuffer::VertexBuffer(const std::vector<GLfloat> &buffer)
    : VertexBuffer(buffer.data(), sizeof(GLfloat) * buffer.size())
{}

VertexBuffer::VertexBuffer(VertexBuffer &&other)
    : idVBO(other.idVBO)
{
    other.idVBO = 0;
}

VertexBuffer& VertexBuffer::operator=(VertexBuffer &&other)
{
    if (this != &other) {
        idVBO = other.idVBO;
        other.idVBO = 0;
    }

    return *this;
}

VertexBuffer::~VertexBuffer()
{
    if (idVBO)
        glDeleteBuffers(1, &idVBO);
}

void VertexBuffer::bind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, idVBO);
}

void VertexBuffer::unbind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}
