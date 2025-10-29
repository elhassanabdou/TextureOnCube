#pragma once

#include <iostream>
#include <glm/glm.hpp>

struct DirectionalLight {
    glm::vec3 direction; float _pad0;
    glm::vec3 ambient;   float _pad1;
    glm::vec3 diffuse;   float _pad2;
    glm::vec3 specular;  float _pad3;
};
