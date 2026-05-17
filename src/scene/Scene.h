#pragma once

#include <vector>
#include <glm/glm.hpp>

#include "renderer/Camera.h"
#include "scene/ModelInstance.h"

class Scene {
public:
    Scene();

    Camera& GetCamera();
    const Camera& GetCamera() const;

    glm::vec3& GetLightDirection();
    const glm::vec3& GetLightDirection() const;

    std::vector<ModelInstance>& GetModelInstances();
    const std::vector<ModelInstance>& GetModelInstances() const;

    ModelInstance& AddModelInstance(Model* model);

    int GetSelectedModelInstanceIndex() const;
    void SetSelectedModelInstanceIndex(int index);

    ModelInstance* GetSelectedModelInstance();
    const ModelInstance* GetSelectedModelInstance() const;

private:
    Camera camera_{};
    glm::vec3 lightDirection_{-0.4f, -1.0f, -0.3f};

    std::vector<ModelInstance> modelInstances_{};

    int selectedModelInstanceIndex_ = -1;
};


