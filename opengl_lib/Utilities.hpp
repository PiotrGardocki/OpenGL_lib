#include <cassert>

#define OPENGL_CALL(x) \
do { \
    clearOpenGLErrors(); \
    x; \
    assert(checkOpenGLErrors(#x, __FILE__, __LINE__)); \
} while (0)

void clearOpenGLErrors();
bool checkOpenGLErrors(const char *statement, const char *file, int line);
