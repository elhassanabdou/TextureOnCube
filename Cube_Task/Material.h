#pragma once

#include <iostream>
#include <glm/glm.hpp>

struct Material
{
    glm::vec3 ambient;
    float _pad0;
    glm::vec3 diffuse;
    float _pad1;
    glm::vec3 specular;
    float shininess;
};