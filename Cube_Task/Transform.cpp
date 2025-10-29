#include "Transform.h"

void Transform::setPosition(const glm::vec3& pos)
{
    position = pos;
}

void Transform::setScale(const glm::vec3& sc)
{
    scale = sc;
}

void Transform::setRotation(const glm::vec3& rot)
{
    rotation = rot;
}

const glm::vec3& Transform::getPosition() const
{
    return position;
}

const glm::vec3& Transform::getScale() const
{
    return scale;
}

const glm::vec3& Transform::getRotation() const
{
    return rotation;
}

glm::mat4 Transform::getModelMatrix() const
{
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);

    model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1, 0, 0));
    model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0, 1, 0));
    model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0, 0, 1));

    model = glm::scale(model, scale);
    return model;
}
