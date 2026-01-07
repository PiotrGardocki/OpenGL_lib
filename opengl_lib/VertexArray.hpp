#pragma once
#include <GL/glew.h>
#include <vector>
#include "VertexBuffer.hpp"
#include "BufferLayout.hpp"

class VertexArray {
public:
    VertexArray();
    VertexArray(const VertexArray&) = delete;
    VertexArray(VertexArray &&other);

    VertexArray& operator=(const VertexArray&) = delete;
    VertexArray& operator=(VertexArray &&other);

    ~VertexArray();

    void addBuffer(const VertexBuffer &vbo, const BufferLayout &layout);
    size_t getAttributesCount() const { return attributesCount; };

    void bind() const;
    void unbind() const;

private:
    GLuint idVAO;
    size_t attributesCount = 0;
};
