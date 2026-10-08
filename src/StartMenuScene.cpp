#include "headers/StartMenuScene.h"
#include <raylib.h>

StartMenuScene::StartMenuScene() = default;
StartMenuScene::~StartMenuScene() = default;

bool StartMenuScene::Initialize() {
    return true;
}

void StartMenuScene::Update(float /*dt*/) {
    // SHouldnt need to update, but animations or other things could be added here
}

void StartMenuScene::Draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
	// Placeholder menu, need to add load game, settings, and scale properly for different resolutions
    DrawText("Start Menu", 200, 120, 40, DARKGRAY);
    DrawText("Press ENTER for New Game", 180, 220, 20, GRAY);
    DrawText("Press ESC to Quit", 200, 260, 20, LIGHTGRAY);
    EndDrawing();
}

void StartMenuScene::HandleInput() {

    if (IsKeyPressed(KEY_ENTER)) {
        RequestSceneChange(SCENE_NUMBER::Game);
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        RequestSceneChange(SCENE_NUMBER::Quit);
	}
}