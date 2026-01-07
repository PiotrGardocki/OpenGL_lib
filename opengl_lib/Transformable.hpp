#pragma once
#include <glm/glm.hpp>

class Transformable
{
public:
    virtual ~Transformable() {}

    void setTranslation(const glm::vec3 &offset);
    void translate(const glm::vec3 &offset);
    void setTranslationX(float offset);
    void translateX(float offset);
    void setTranslationY(float offset);
    void translateY(float offset);
    void setTranslationZ(float offset);
    void translateZ(float offset);

    void setRotation(const glm::vec3 &angles);
    void rotate(const glm::vec3 &angles);
    void setRotationX(float angle);
    void rotateX(float angle);
    void setRotationY(float angle);
    void rotateY(float angle);
    void setRotationZ(float angle);
    void rotateZ(float angle);

    void setScale(const glm::vec3 &factor);
    void scale(const glm::vec3 &factor);
    void setScaleX(float factor);
    void scaleX(float factor);
    void setScaleY(float factor);
    void scaleY(float factor);
    void setScaleZ(float factor);
    void scaleZ(float factor);

    void setOrigin(const glm::vec3 &origin);

    const glm::vec3& getTranslation() const;
    const glm::vec3& getRotation() const;
    const glm::vec3& getScale() const;
    const glm::vec3& getOrigin() const;

    const glm::mat4& getModelMatrix() const;
    // const glm::mat4& getInverseMatrix() const;

private:
    glm::vec3 origin = glm::vec3(0);
    glm::vec3 translation = glm::vec3(0);
    glm::vec3 rotation = glm::vec3(0);
    glm::vec3 scaling = glm::vec3(1);

    mutable glm::mat4 matrix = glm::mat4(1);
    mutable bool updateNeeded = true;
};
