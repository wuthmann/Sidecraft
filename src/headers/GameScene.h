#pragma once

#include "Scene.h"

class GameScene : public Scene {
public:
    GameScene();
    ~GameScene() override;

    bool Initialize() override;
    void Update(float dt) override;
    void Draw() override;
    void HandleInput() override;

private:
    float elapsed;
};