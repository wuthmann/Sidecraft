#pragma once

#include "Scene.h"
#include "Background.h"

class StartMenuScene : public Scene {
public:
    StartMenuScene();
    ~StartMenuScene() override;

    bool Initialize() override;
    void Update(float dt) override;
    void Draw() override;
    void HandleInput() override;

private:
    Background background;
};