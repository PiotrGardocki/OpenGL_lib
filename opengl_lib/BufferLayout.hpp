#pragma once
#include <GL/glew.h>
#include <vector>

struct BufferElement {
    GLint count;
    GLenum type;

    BufferElement(GLint count, GLenum type) : count(count), type(type) {}
    unsigned getElementSize() const;
};

class BufferLayout {
public:
    void addElementGLfloat(GLint count);

    inline const std::vector<BufferElement>& getElements() const
    { return elements; }

    inline GLsizei getStrideSize() const
    { return strideSize; }

private:
    std::vector<BufferElement> elements;
    GLsizei strideSize = 0;
};
