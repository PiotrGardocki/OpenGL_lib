#include "ShaderProgram.hpp"
#include <glm/gtc/type_ptr.hpp>

static unsigned long getFileLength(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Can't open the file %s!\n", filename);
        exit(1);
    }

    unsigned long fileSize;

    fseek(file, 0, SEEK_END);
    fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);
    fclose(file);

    return fileSize;
}

static GLchar* loadShaderFile(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Nie moge otworzyc pliku %s!\n", filename);
        exit(1);
    }

    unsigned long fileSize;

    fseek(file, 0, SEEK_END);
    fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (fileSize == 0) {
        printf("Plik %s jest pusty!\n", filename);
        exit(1);
    }

    GLchar *ShaderSource = (GLchar *)malloc(sizeof(GLchar) * (fileSize + 1));
    if (ShaderSource == NULL) {
        printf("Nie moge zaalokowac %ld bajtow \n", fileSize + 1);
        exit(1);
    }

    int bytesRead = 0;
    char c;
    while ((c = fgetc(file)) != EOF && bytesRead < fileSize - 1) {
        ShaderSource[bytesRead++] = c;
    }

    ShaderSource[bytesRead] = '\0';

    fclose(file);
    return ShaderSource;
}

static void checkShaderForErrors(GLuint shader)
{
    GLint status;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);

    if (status != GL_TRUE) {
        printf("OpenGL Error!\n");
        GLint logLength;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        char *log = new char[logLength];
        glGetShaderInfoLog(shader, logLength, NULL, log);
        printf("LOG: %s\n", log);
        delete[] log;
    }
}

static void checkProgramForErrors(GLuint program, GLenum mode)
{
    GLint status;
    glGetProgramiv(program, mode, &status);

    if (status != GL_TRUE) {
        switch (mode) {
            case GL_LINK_STATUS:
                printf("Blad konsolidacji programu!\n");
                break;
            case GL_VALIDATE_STATUS:
                printf("Blad walidacji programu!\n");
                break;
            default:
                printf("Inny blad programu!\n");
        }

        GLint logLength;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
        char *log = new char[logLength];
        glGetProgramInfoLog(program, logLength, NULL, log);
        printf("LOG: %s\n", log);
        delete[] log;
    }
}

static GLuint loadShader(GLuint MODE, const char *filename)
{
    GLuint shader = glCreateShader(MODE);

    GLchar *code = loadShaderFile(filename);

    glShaderSource(shader, 1, &code, NULL);
    glCompileShader(shader);
    checkShaderForErrors(shader);

    delete[] code;
    return shader;
}

static void linkAndValidateProgram(GLuint program)
{
    glLinkProgram(program);
    checkProgramForErrors(program, GL_LINK_STATUS);

    // glValidateProgram(program);
    // checkProgramForErrors(program, GL_VALIDATE_STATUS);
}

ShaderProgram::ShaderProgram(const std::string &vertexShaderFilepath,
                             const std::string &fragmentShaderFilepath)
{
    idProgram = glCreateProgram();
    glAttachShader(idProgram,
                   loadShader(GL_VERTEX_SHADER, vertexShaderFilepath.c_str()));
    glAttachShader(idProgram,
                   loadShader(GL_FRAGMENT_SHADER, fragmentShaderFilepath.c_str()));
    linkAndValidateProgram(idProgram);
}

ShaderProgram::ShaderProgram(const std::string &vertexShaderFilepath,
                             const std::string &geometryShaderFilepath,
                             const std::string &fragmentShaderFilepath)
{
    idProgram = glCreateProgram();
    glAttachShader(idProgram,
                   loadShader(GL_VERTEX_SHADER, vertexShaderFilepath.c_str()));
    glAttachShader(idProgram,
                   loadShader(GL_GEOMETRY_SHADER, geometryShaderFilepath.c_str()));
    glAttachShader(idProgram,
                   loadShader(GL_FRAGMENT_SHADER, fragmentShaderFilepath.c_str()));
    linkAndValidateProgram(idProgram);
}

ShaderProgram::ShaderProgram(ShaderProgram &&other)
    : idProgram(other.idProgram)
{
    other.idProgram = 0;
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram &&other)
{
    if (this != &other) {
        idProgram = other.idProgram;
        other.idProgram = 0;
    }

    return *this;
}

ShaderProgram::~ShaderProgram()
{
    if (idProgram)
        glDeleteProgram(idProgram);
}

void ShaderProgram::use() const
{
    glUseProgram(idProgram);
}

void ShaderProgram::unUse() const
{
    glUseProgram(0);
}

void ShaderProgram::setUniform1i(const std::string &name, GLint v1)
{
    glUniform1i(glGetUniformLocation(idProgram, name.c_str()), v1);
}

void ShaderProgram::setUniform1ui(const std::string &name, GLuint v1)
{
    glUniform1ui(glGetUniformLocation(idProgram, name.c_str()), v1);
}

void ShaderProgram::setUniform1f(const std::string &name, GLfloat v1)
{
    glUniform1f(glGetUniformLocation(idProgram, name.c_str()), v1);
}

void ShaderProgram::setUniform1i(const std::string &name, const glm::ivec1 &v)
{
    setUniform1i(name, v.x);
}

void ShaderProgram::setUniform1ui(const std::string &name, const glm::uvec1 &v)
{
    setUniform1ui(name, v.x);
}

void ShaderProgram::setUniform1f(const std::string &name, const glm::vec1 &v)
{
    setUniform1f(name, v.x);
}

void ShaderProgram::setUniform2i(const std::string &name, GLint v1, GLint v2)
{
    glUniform2i(glGetUniformLocation(idProgram, name.c_str()), v1, v2);
}

void ShaderProgram::setUniform2ui(const std::string &name, GLuint v1, GLuint v2)
{
    glUniform2ui(glGetUniformLocation(idProgram, name.c_str()), v1, v2);
}

void ShaderProgram::setUniform2f(const std::string &name, GLfloat v1, GLfloat v2)
{
    glUniform2f(glGetUniformLocation(idProgram, name.c_str()), v1, v2);
}

void ShaderProgram::setUniform2i(const std::string &name, const glm::ivec2 &v)
{
    setUniform2i(name, v.x, v.y);
}

void ShaderProgram::setUniform2ui(const std::string &name, const glm::uvec2 &v)
{
    setUniform2ui(name, v.x, v.y);
}

void ShaderProgram::setUniform2f(const std::string &name, const glm::vec2 &v)
{
    setUniform2f(name, v.x, v.y);
}

void ShaderProgram::setUniform3i(const std::string &name, GLint v1, GLint v2, GLint v3)
{
    glUniform3i(glGetUniformLocation(idProgram, name.c_str()), v1, v2, v3);
}

void ShaderProgram::setUniform3ui(const std::string &name, GLuint v1, GLuint v2, GLuint v3)
{
    glUniform3ui(glGetUniformLocation(idProgram, name.c_str()), v1, v2, v3);
}

void ShaderProgram::setUniform3f(const std::string &name, GLfloat v1, GLfloat v2, GLfloat v3)
{
    glUniform3f(glGetUniformLocation(idProgram, name.c_str()), v1, v2, v3);
}

void ShaderProgram::setUniform3i(const std::string &name, const glm::ivec3 &v)
{
    setUniform3i(name, v.x, v.y, v.z);
}

void ShaderProgram::setUniform3ui(const std::string &name, const glm::uvec3 &v)
{
    setUniform3ui(name, v.x, v.y, v.z);
}

void ShaderProgram::setUniform3f(const std::string &name, const glm::vec3 &v)
{
    setUniform3f(name, v.x, v.y, v.z);
}

void ShaderProgram::setUniform4i(const std::string &name, GLint v1, GLint v2, GLint v3, GLint v4)
{
    glUniform4i(glGetUniformLocation(idProgram, name.c_str()), v1, v2, v3, v4);
}

void ShaderProgram::setUniform4ui(const std::string &name, GLuint v1, GLuint v2, GLuint v3, GLuint v4)
{
    glUniform4ui(glGetUniformLocation(idProgram, name.c_str()), v1, v2, v3, v4);
}

void ShaderProgram::setUniform4f(const std::string &name, GLfloat v1, GLfloat v2, GLfloat v3, GLfloat v4)
{
    glUniform4f(glGetUniformLocation(idProgram, name.c_str()), v1, v2, v3, v4);
}

void ShaderProgram::setUniform4i(const std::string &name, const glm::ivec4 &v)
{
    setUniform4i(name, v.x, v.y, v.z, v.w);
}

void ShaderProgram::setUniform4ui(const std::string &name, const glm::uvec4 &v)
{
    setUniform4ui(name, v.x, v.y, v.z, v.w);
}

void ShaderProgram::setUniform4f(const std::string &name, const glm::vec4 &v)
{
    setUniform4f(name, v.x, v.y, v.z, v.w);
}

void ShaderProgram::setUniformMatrix3fv(const std::string &name, const glm::mat3 &m)
{
    glUniformMatrix4fv(glGetUniformLocation(idProgram, name.c_str()),
                       1, GL_FALSE, glm::value_ptr(m));
}

void ShaderProgram::setUniformMatrix4fv(const std::string &name, const glm::mat4 &m)
{
    glUniformMatrix4fv(glGetUniformLocation(idProgram, name.c_str()),
                       1, GL_FALSE, glm::value_ptr(m));
}
