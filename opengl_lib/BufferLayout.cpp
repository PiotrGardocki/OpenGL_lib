#include "BufferLayout.hpp"
#include <cassert>

unsigned BufferElement::getElementSize() const
{
    unsigned typeSize = 0;

    switch (type)
    {
    case GL_FLOAT:
        typeSize = sizeof(GLfloat);
        break;
    default:
        assert(false);
        break;
    }

    return count * typeSize;
}

void BufferLayout::addElementGLfloat(GLint count)
{
    elements.emplace_back(count, (GLenum)GL_FLOAT);
    strideSize += elements.back().getElementSize();
}
