#include "headers/StartMenuScene.h"
#include <raylib.h>

StartMenuScene::StartMenuScene() = default;
StartMenuScene::~StartMenuScene() = default;

bool StartMenuScene::Initialize() {
    background.LoadTextures();
    return true;
}

void StartMenuScene::Update(float /*dt*/) {
    // Add background scrolling or menu animations here if needed
}

void StartMenuScene::Draw() {
    BeginDrawing();
    ClearBackground(SKYBLUE);

    // Draw the game background across the current screen dimensions
    GameCamera dummyCamera;
    dummyCamera.Initialize(Vector2{ 0.0f, 0.0f });
    background.Render(dummyCamera);

    // Subtle dark overlay so menu text stays easy to read over the background
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.35f));

    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    const char* titleText = "SideCraft";
    int titleSize = 72;
    int titleX = (screenW - MeasureText(titleText, titleSize)) / 2;
    int titleY = screenH / 2 - 120;

    const char* startText = "Press ENTER for New Game";
    int startSize = 32;
    int startX = (screenW - MeasureText(startText, startSize)) / 2;
    int startY = screenH / 2 + 5;

    const char* controlsText = "Press TAB to View Controls";
    int controlsSize = 32;
    int controlsX = (screenW - MeasureText(controlsText, controlsSize)) / 2;
    int controlsY = screenH / 2 + 55;

    const char* quitText = "Press ESC to Quit";
    int quitSize = 32;
    int quitX = (screenW - MeasureText(quitText, quitSize)) / 2;
    int quitY = screenH / 2 + 105;

    DrawText(titleText, titleX + 3, titleY + 3, titleSize, BLACK);
    DrawText(titleText, titleX, titleY, titleSize, RAYWHITE);

	DrawText(controlsText, controlsX + 2, controlsY + 2, controlsSize, BLACK);
	DrawText(controlsText, controlsX, controlsY, controlsSize, RAYWHITE);

    DrawText(startText, startX + 2, startY + 2, startSize, BLACK);
    DrawText(startText, startX, startY, startSize, RAYWHITE);

    // Draw a soft shadow behind each label for contrast
    DrawText(titleText, titleX + 2, titleY + 2, titleSize, BLACK);
    DrawText(titleText, titleX, titleY, titleSize, RAYWHITE);

    DrawText(quitText, quitX + 2, quitY + 2, quitSize, BLACK);
    DrawText(quitText, quitX, quitY, quitSize, LIGHTGRAY);

    EndDrawing();
}

void StartMenuScene::HandleInput() {
    if (IsKeyPressed(KEY_ENTER)) {
        RequestSceneChange(SCENE_NUMBER::Game);
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        RequestSceneChange(SCENE_NUMBER::Quit);
    }
    if (IsKeyPressed(KEY_TAB)) {
        RequestSceneChange(SCENE_NUMBER::Controls);
	}
}