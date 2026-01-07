#include "Utilities.hpp"
#include <GL/glew.h>
#include <iostream>

void clearOpenGLErrors()
{
    while (glGetError() != GL_NO_ERROR);
}

bool checkOpenGLErrors(const char *statement, const char *file, int line)
{
    GLenum error;
    bool ret = true;

    while ((error = glGetError()) != GL_NO_ERROR) {
        std::cout << "[OpenGL Error] (" << error << "): " << file << ":"
                  << line << ", " << statement << std::endl;
        ret = false;
    }

    return ret;
}
