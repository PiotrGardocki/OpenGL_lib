#include "Camera.hpp"
#include <glm/gtc/matrix_transform.hpp>

void Camera::moveX(float distance)
{
    translateX += distance;
}

void Camera::moveY(float distance)
{
    translateY += distance;
}

void Camera::moveZ(float distance)
{
    translateZ += distance;
}

void Camera::rotateX(float distance)
{
    rotationX += distance;
}

void Camera::rotateY(float distance)
{
    rotationY += distance;
}

glm::mat4 Camera::getViewMatrix() const
{
    glm::mat4 matView = glm::mat4x4(1);
    matView = glm::translate(matView, glm::vec3(translateX,
                                                translateY,
                                                translateZ));
    matView = glm::rotate(matView, rotationX, glm::vec3(1, 0, 0));
    matView = glm::rotate(matView, rotationY, glm::vec3(0, 1, 0));

    return matView;
}

glm::vec3 Camera::getCameraPosition() const
{
    glm::mat4 modelViewT = transpose(getViewMatrix());

    glm::vec3 n1(modelViewT[0]);
    glm::vec3 n2(modelViewT[1]);
    glm::vec3 n3(modelViewT[2]);

    float d1(modelViewT[0].w);
    float d2(modelViewT[1].w);
    float d3(modelViewT[2].w);

    glm::vec3 n2n3 = cross(n2, n3);
    glm::vec3 n3n1 = cross(n3, n1);
    glm::vec3 n1n2 = cross(n1, n2);

    glm::vec3 top = (n2n3 * d1) + (n3n1 * d2) + (n1n2 * d3);
    float denom = dot(n1, n2n3);

    return top / -denom;
}
