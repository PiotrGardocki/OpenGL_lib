#include "Transformable.hpp"
#include <glm/gtc/matrix_transform.hpp>

void Transformable::setTranslation(const glm::vec3 &offset)
{
    translation = offset;
    updateNeeded = true;
}

void Transformable::translate(const glm::vec3 &offset)
{
    translation += offset;
    updateNeeded = true;
}

void Transformable::setTranslationX(float offset)
{
    translation.x = offset;
    updateNeeded = true;
}

void Transformable::translateX(float offset)
{
    translation.x += offset;
    updateNeeded = true;
}

void Transformable::setTranslationY(float offset)
{
    translation.y = offset;
    updateNeeded = true;
}

void Transformable::translateY(float offset)
{
    translation.y += offset;
    updateNeeded = true;
}

void Transformable::setTranslationZ(float offset)
{
    translation.z = offset;
    updateNeeded = true;
}

void Transformable::translateZ(float offset)
{
    translation.z += offset;
    updateNeeded = true;
}

void Transformable::setRotation(const glm::vec3 &angles)
{
    rotation = angles;
    updateNeeded = true;
}

void Transformable::rotate(const glm::vec3 &angles)
{
    rotation += angles;
    updateNeeded = true;
}

void Transformable::setRotationX(float angle)
{
    rotation.x = angle;
    updateNeeded = true;
}

void Transformable::rotateX(float angle)
{
    rotation.x += angle;
    updateNeeded = true;
}

void Transformable::setRotationY(float angle)
{
    rotation.y = angle;
    updateNeeded = true;
}

void Transformable::rotateY(float angle)
{
    rotation.y += angle;
    updateNeeded = true;
}

void Transformable::setRotationZ(float angle)
{
    rotation.z = angle;
    updateNeeded = true;
}

void Transformable::rotateZ(float angle)
{
    rotation.z += angle;
    updateNeeded = true;
}

void Transformable::setScale(const glm::vec3 &factor)
{
    scaling = factor;
    updateNeeded = true;
}

void Transformable::scale(const glm::vec3 &factor)
{
    scaling *= factor;
    updateNeeded = true;
}

void Transformable::setScaleX(float factor)
{
    scaling.x = factor;
    updateNeeded = true;
}

void Transformable::scaleX(float factor)
{
    scaling.x *= factor;
    updateNeeded = true;
}

void Transformable::setScaleY(float factor)
{
    scaling.y = factor;
    updateNeeded = true;
}

void Transformable::scaleY(float factor)
{
    scaling.y *= factor;
    updateNeeded = true;
}

void Transformable::setScaleZ(float factor)
{
    scaling.z = factor;
    updateNeeded = true;
}

void Transformable::scaleZ(float factor)
{
    scaling.z *= factor;
    updateNeeded = true;
}

void Transformable::setOrigin(const glm::vec3 &origin_)
{
    origin = origin_;
    updateNeeded = true;
}

const glm::vec3 &Transformable::getTranslation() const
{
    return translation;
}

const glm::vec3 &Transformable::getRotation() const
{
    return rotation;
}

const glm::vec3 &Transformable::getScale() const
{
    return scaling;
}

const glm::vec3 &Transformable::getOrigin() const
{
    return origin;
}

const glm::mat4 &Transformable::getModelMatrix() const
{
    if (updateNeeded) {
        glm::mat4 model = glm::mat4(1);
        model = glm::translate(model, translation + origin);
        model = glm::rotate(model, rotation.x, glm::vec3(1, 0, 0));
        model = glm::rotate(model, rotation.y, glm::vec3(0, 1, 0));
        model = glm::rotate(model, rotation.z, glm::vec3(0, 0, 1));
        model = glm::scale(model, scaling);
        model = glm::translate(model, -origin);

        matrix = model;
        updateNeeded = false;
    }

    return matrix;
}
