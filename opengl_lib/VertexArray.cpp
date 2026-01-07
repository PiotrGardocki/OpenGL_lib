#include "VertexArray.hpp"

VertexArray::VertexArray()
{
    glGenVertexArrays(1, &idVAO);
    glBindVertexArray(idVAO);
}

VertexArray::VertexArray(VertexArray &&other)
    : idVAO(other.idVAO)
{
    other.idVAO = 0;
}

VertexArray& VertexArray::operator=(VertexArray &&other)
{
    if (this != &other) {
        idVAO = other.idVAO;
        other.idVAO = 0;
    }

    return *this;
}

VertexArray::~VertexArray()
{
    if (idVAO)
        glDeleteVertexArrays(1, &idVAO);
}

void VertexArray::addBuffer(const VertexBuffer &vbo, const BufferLayout &layout)
{
    bind();
    vbo.bind();

    unsigned offset = 0;
    const auto &elements = layout.getElements();

    for (size_t i = 0; i < elements.size(); i++) {
        glVertexAttribPointer(i + attributesCount, elements[i].count,
                              elements[i].type, GL_FALSE,
                              layout.getStrideSize(), (void*)(uintptr_t)offset);
        glEnableVertexAttribArray(i + attributesCount);
        offset += elements[i].getElementSize();
    }

    attributesCount += elements.size();
}

void VertexArray::bind() const
{
    glBindVertexArray(idVAO);
}

void VertexArray::unbind() const
{
    glBindVertexArray(0);
}
