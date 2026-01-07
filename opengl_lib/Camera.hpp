#pragma once
#include "glm/glm.hpp"

class Camera {
public:
    Camera() = default;

    void moveX(float distance);
    void moveY(float distance);
    void moveZ(float distance);

    void rotateX(float distance);
    void rotateY(float distance);

    glm::mat4 getViewMatrix() const;
    glm::vec3 getCameraPosition() const;

private:
    float translateX = 0.0f;
    float translateY = 0.0f;
    float translateZ = -2.0f;
    float rotationX = 0.0f;
    float rotationY = 0.0f;
};
