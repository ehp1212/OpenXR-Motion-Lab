#include "Scene.h"

Scene::Scene() = default;

Camera& Scene::GetCamera() {
    return camera_;
}

const Camera& Scene::GetCamera() const {
    return camera_;
}

glm::vec3& Scene::GetLightDirection() {
    return lightDirection_;
}

const glm::vec3& Scene::GetLightDirection() const {
    return lightDirection_;
}

std::vector<ModelInstance>& Scene::GetModelInstances() {
    return modelInstances_;
}

const std::vector<ModelInstance>& Scene::GetModelInstances() const {
    return modelInstances_;
}

ModelInstance &Scene::AddModelInstance(Model *model) {
    ModelInstance instance{};
    instance.model = model;

    modelInstances_.push_back(instance);
    return modelInstances_.back();
}
