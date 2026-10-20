#pragma once

#include "SceneManager.h"

class Scene {
public:
    Scene();
    virtual ~Scene();

    // Called when scene is created, if it fails return false, not implemented yet
    virtual bool Initialize() = 0;

	// Update in seconds since last frame, not implemented yet 
    virtual void Update(float dt) = 0;

    // Draw frame, not implemented yet
    virtual void Draw() = 0;

    // Immediate input handling.
    virtual void HandleInput() = 0;

    // Returns the next scene
    SCENE_NUMBER RequestedScene() const;

protected:
    void RequestSceneChange(SCENE_NUMBER scene);

private:
    SCENE_NUMBER requestedScene;
};