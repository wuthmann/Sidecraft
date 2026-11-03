#pragma once

#include "Scene.h"
#include "GameCamera.h"
#include "World.h"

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
    GameCamera camera;
    World world;

    //TODO player
};