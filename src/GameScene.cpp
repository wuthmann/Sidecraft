#include "headers/GameScene.h"
#include <raylib.h>

// Start scene at 0 seconds
GameScene::GameScene()
    : elapsed(0.0f) {
}

GameScene::~GameScene() = default;

bool GameScene::Initialize() {
    // Disable raylib's built-in exit key (ESC) so it can be used to open the menu
    SetExitKey(KEY_NULL);

    elapsed = 0.0f;
    return true;
}

void GameScene::Update(float dt) {
    elapsed += dt;
}

void GameScene::Draw() {
    BeginDrawing();
    // Black background
    ClearBackground(BLACK);
    // Temporary text for testing
    DrawText("Game Scene", 200, 120, 40, RAYWHITE);
    DrawText("Press ESC to return to Menu", 140, 220, 20, LIGHTGRAY);
    EndDrawing();
}

void GameScene::HandleInput() {
    // Switch to start menu on ESC
    if (IsKeyPressed(KEY_ESCAPE)) {
        RequestSceneChange(SCENE_NUMBER::StartMenu);
    }
}