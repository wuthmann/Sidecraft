#pragma once

#include "Scene.h"
#include "Background.h"

class ControlsScene : public Scene {
public:
    ControlsScene();
    ~ControlsScene() override;

    bool Initialize() override;
    void Update(float dt) override;
    void Draw() override;
    void HandleInput() override;
private:
    Background background;
};