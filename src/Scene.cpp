#include "headers/Scene.h"

// Default to no scene
Scene::Scene()
    : requestedScene(SCENE_NUMBER::None) {
}

Scene::~Scene() = default;

// Returns the next scene  or none if no change requested
SCENE_NUMBER Scene::RequestedScene() const {
    return requestedScene;
}

// Change to the specified scene
void Scene::RequestSceneChange(SCENE_NUMBER scene) {
    requestedScene = scene;
}