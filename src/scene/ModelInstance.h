#pragma once

#include <glm/glm.hpp>
#include "renderer/Model.h"

struct ModelInstance {
    Model* model = nullptr;

    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 rotation = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f);

    glm::vec3 baseColor = glm::vec3(1.0f, 1.0f, 1.0f);
};