#include "headers/GameScene.h"

#include <cmath>
#include <raylib.h>

// Start scene at 0 seconds
GameScene::GameScene(){

    elapsed = 0;

}

GameScene::~GameScene() = default;

bool GameScene::Initialize() {
    // Disable raylib's built-in exit key (ESC) so it can be used to open the menu
    SetExitKey(KEY_NULL);

    elapsed = 0.0f;

    world.GenerateWorld(GetRandomValue(0, 100)); //seed random for now

    camera.Initialize(Vector2(WORLD_WIDTH * TILE_SIZE / 2.0, SURFACE_BASE * TILE_SIZE)); //0,0 for now

    return true;
}

void GameScene::Update(float dt) {
    elapsed += dt;
    camera.Update(dt);
}

void GameScene::Draw() {

    BeginDrawing();
    ClearBackground(SKYBLUE);
    camera.BeginMode();

    world.Render(camera);

    camera.EndMode();

    DrawFPS(10, 10);

    EndDrawing();
}

void GameScene::HandleInput() {
    // Switch to start menu on ESC
    if (IsKeyPressed(KEY_ESCAPE)) {
        RequestSceneChange(SCENE_NUMBER::StartMenu);
    }
}