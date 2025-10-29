#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader.h"

class Transform
{
private:
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 scale = glm::vec3(1.0f);
    glm::vec3 rotation = glm::vec3(0.0f);

public:
    Transform() = default;

    void setPosition(const glm::vec3& pos);
    void setScale(const glm::vec3& sc);
    void setRotation(const glm::vec3& rot);

    const glm::vec3& getPosition() const;
    const glm::vec3& getScale() const;
    const glm::vec3& getRotation() const;

    glm::mat4 getModelMatrix() const;
};
