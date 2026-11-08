#pragma once

#include "Scene.h"
#include "GameCamera.h"
#include "World.h"
#include "Player.h"

class GameScene : public Scene {
public:
    GameScene();
    ~GameScene() override;

    bool Initialize() override;
    void Update(float dt) override;
    void Draw() override;
    void HandleInput() override;

    //gameplay functions
	bool DestroyTile(int x, int y);
	bool PlaceTile(int x, int y);

private:

    float elapsed;
    GameCamera camera;
    World world;
    Player player;

    //TODO player
};