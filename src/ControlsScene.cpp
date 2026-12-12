#include "headers/ControlsScene.h"
#include <raylib.h>

ControlsScene::ControlsScene() = default;
ControlsScene::~ControlsScene() = default;

bool ControlsScene::Initialize() {
    // Disable raylib's built-in exit key (ESC) so it can be used to open the menu
    SetExitKey(KEY_NULL);
    background.LoadTextures();
    return true;
}

void ControlsScene::Update(float /*dt*/) {
}

void ControlsScene::Draw() {
    BeginDrawing();
    ClearBackground(SKYBLUE);

    GameCamera dummyCamera;
    dummyCamera.Initialize(Vector2{ 0.0f, 0.0f });
    background.Render(dummyCamera);

    // Subtle dark overlay so menu text stays easy to read over the background
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.35f));

    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    const char* titleText = "Controls";
    int titleSize = 72;
    int titleX = (screenW - MeasureText(titleText, titleSize)) / 2;
    int titleY = screenH / 2 - 300;

    DrawText(titleText, titleX + 3, titleY + 3, titleSize, BLACK);
    DrawText(titleText, titleX, titleY, titleSize, RAYWHITE);

	const int controlsX = screenW / 2 - 250;
	const int controlsY = screenH / 2 - 125;
    const int RowHeight = 32;
    const int labelSize = 24;
    //store text in array, put control and action in seperate colums to draw different colours
    const char* controlsText[][2] = {
        {"A / D", "Move"},
        {"SPACE", "Jump"},
        {"LEFT MOUSE", "Attack / Destroy block"},
        {"RIGHT MOUSE", "Place block"},
        {"1 - 0", "Select hotbar slot"},
        {"P", "Craft pickaxe (requires 3 wood)"},
        {"L", "Craft sword (requires 2 iron, 1 wood)"},
        {"M", "Craft armour (requires 5 iron)"},
        {"R", "Show block highlights"},
        {"F5 / F9", "Save / Load game"},
        {"ESC", "Return to main menu"}
    };
    //iterate through array and draw text, move down each time
    for (int i = 0; i < 10; ++i) {
        const int rowY = controlsY + i * RowHeight;
        DrawText(controlsText[i][0], controlsX, rowY, labelSize, GOLD);
        DrawText(controlsText[i][1], controlsX + 220, rowY, labelSize, RAYWHITE);
    }

    EndDrawing();
}

void ControlsScene::HandleInput() {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_TAB)) {
        RequestSceneChange(SCENE_NUMBER::StartMenu);
        return;
    }
}
