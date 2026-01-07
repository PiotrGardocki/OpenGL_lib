#pragma once
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>

class ShaderProgram {
public:
    ShaderProgram(const std::string &vertexShaderFilepath,
                  const std::string &fragmentShaderFilepath);
    ShaderProgram(const std::string &vertexShaderFilepath,
                  const std::string &geometryShaderFilepath,
                  const std::string &fragmentShaderFilepath);
    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram(ShaderProgram &&other);

    ShaderProgram& operator=(const ShaderProgram&) = delete;
    ShaderProgram& operator=(ShaderProgram &&other);

    ~ShaderProgram();

    void use() const;
    void unUse() const;

    void setUniform1i(const std::string &name, GLint v1);
    void setUniform1ui(const std::string &name, GLuint v1);
    void setUniform1f(const std::string &name, GLfloat v1);
    void setUniform1i(const std::string &name, const glm::ivec1 &v);
    void setUniform1ui(const std::string &name, const glm::uvec1 &v);
    void setUniform1f(const std::string &name, const glm::vec1 &v);

    void setUniform2i(const std::string &name, GLint v1, GLint v2);
    void setUniform2ui(const std::string &name, GLuint v1, GLuint v2);
    void setUniform2f(const std::string &name, GLfloat v1, GLfloat v2);
    void setUniform2i(const std::string &name, const glm::ivec2 &v);
    void setUniform2ui(const std::string &name, const glm::uvec2 &v);
    void setUniform2f(const std::string &name, const glm::vec2 &v);

    void setUniform3i(const std::string &name, GLint v1, GLint v2, GLint v3);
    void setUniform3ui(const std::string &name, GLuint v1, GLuint v2, GLuint v3);
    void setUniform3f(const std::string &name, GLfloat v1, GLfloat v2, GLfloat v3);
    void setUniform3i(const std::string &name, const glm::ivec3 &v);
    void setUniform3ui(const std::string &name, const glm::uvec3 &v);
    void setUniform3f(const std::string &name, const glm::vec3 &v);

    void setUniform4i(const std::string &name, GLint v1, GLint v2, GLint v3, GLint v4);
    void setUniform4ui(const std::string &name, GLuint v1, GLuint v2, GLuint v3, GLuint v4);
    void setUniform4f(const std::string &name, GLfloat v1, GLfloat v2, GLfloat v3, GLfloat v4);
    void setUniform4i(const std::string &name, const glm::ivec4 &v);
    void setUniform4ui(const std::string &name, const glm::uvec4 &v);
    void setUniform4f(const std::string &name, const glm::vec4 &v);

    void setUniformMatrix3fv(const std::string &name, const glm::mat3 &m);
    void setUniformMatrix4fv(const std::string &name, const glm::mat4 &m);

private:
    GLuint idProgram;
};
