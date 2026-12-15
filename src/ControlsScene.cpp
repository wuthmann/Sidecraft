#include "headers/ControlsScene.h"
#include <raylib.h>

ControlsScene::ControlsScene() = default;
ControlsScene::~ControlsScene() = default;

bool ControlsScene::Initialize() {
	// Disable raylib's built-in exit key (ESC) so it can be used to open the menu
    SetExitKey(KEY_NULL);
    background.LoadTextures();
    isOpen = false;
    openedFromGameplay = false;
    return true;
}

void ControlsScene::OpenPopup(bool fromGameplay) {
    isOpen = true;
    openedFromGameplay = fromGameplay;
}

void ControlsScene::ClosePopup() {
    isOpen = false;
}

void ControlsScene::Update(float /*dt*/) {}

void ControlsScene::Draw() {
    BeginDrawing();
    ClearBackground(SKYBLUE);

    GameCamera dummyCamera;
    dummyCamera.Initialize(Vector2{ 0.0f, 0.0f });
    background.Render(dummyCamera);

    openedFromGameplay = false;
    DrawOverlay();

    EndDrawing();
}

void ControlsScene::DrawOverlay() {
    const int screenW = GetScreenWidth();
    const int screenH = GetScreenHeight();

    DrawRectangle(0, 0, screenW, screenH, Fade(BLACK, openedFromGameplay ? 0.55f : 0.35f));

    const int panelW = 660;
    const int panelH = 490;
    const int panelX = (screenW - panelW) / 2;
    const int panelY = (screenH - panelH) / 2;

    if (openedFromGameplay) {
        DrawRectangle(panelX, panelY, panelW, panelH, Fade(DARKGRAY, 0.95f));
        DrawRectangleLines(panelX, panelY, panelW, panelH, RAYWHITE);
    }

    const char* titleText = openedFromGameplay ? "Paused - Controls" : "Controls";
    const int titleSize = openedFromGameplay ? 44 : 72;
    const int titleX = (screenW - MeasureText(titleText, titleSize)) / 2;
    const int titleY = openedFromGameplay ? (panelY + 24) : (screenH / 2 - 300);

    DrawText(titleText, titleX + 3, titleY + 3, titleSize, BLACK);
    DrawText(titleText, titleX, titleY, titleSize, RAYWHITE);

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
        {"TAB", openedFromGameplay ? "Resume game" : "Close controls"}
    };

    const int rowCount = sizeof(controlsText) / sizeof(controlsText[0]);
    const int controlsX = openedFromGameplay ? (panelX + 40) : (screenW / 2 - 250);
    const int controlsY = openedFromGameplay ? (panelY + 90) : (screenH / 2 - 125);
    const int rowHeight = openedFromGameplay ? 31 : 32;
    const int labelSize = openedFromGameplay ? 21 : 24;
    const int actionOffsetX = openedFromGameplay ? 190 : 220;

    for (int i = 0; i < rowCount; ++i) {
        const int rowY = controlsY + i * rowHeight;
        DrawText(controlsText[i][0], controlsX, rowY, labelSize, GOLD);
        DrawText(controlsText[i][1], controlsX + actionOffsetX, rowY, labelSize, RAYWHITE);
    }
}

void ControlsScene::HandleInput() {
    if (IsKeyPressed(KEY_TAB) || IsKeyPressed(KEY_ESCAPE)) {
        if (openedFromGameplay) {
            ClosePopup();
        }
        else {
            RequestSceneChange(SCENE_NUMBER::StartMenu);
        }
    }
}