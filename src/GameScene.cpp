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
    
    camera.Initialize(Vector2(0.f, 0.f)); //0,0 for now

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

    for (int i = -10; i <= 10; i++) {
        DrawRectangle(i * 80, 0, 50, 50, BLACK);
    }


    camera.EndMode();
    EndDrawing();
}

void GameScene::HandleInput() {
    // Switch to start menu on ESC
    if (IsKeyPressed(KEY_ESCAPE)) {
        RequestSceneChange(SCENE_NUMBER::StartMenu);
    }
}