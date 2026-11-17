#include "headers/PlayerUI.h"
#include <cstdio>
#include <raylib.h>

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

// Forward declaration 
class SceneManager;

PlayerUI::PlayerUI(Health* healthPtr, int slots)
    : playerHealthRef(healthPtr), selectedSlot(0), hotbarSlots(slots) {
}

void PlayerUI::Update() {
    // Number keys 1-N select hotbar slots
    for (int i = 0; i < hotbarSlots; i++) {
        if (IsKeyPressed(KEY_ONE + i)) {
            selectedSlot = i;
        }
    }
}

// Draw loop: Renders health bar and hotbar UI elements
void PlayerUI::DrawUI() {
    // Safety check in case pointer is null
    if (!playerHealthRef) return;

	// Gets health and sets health bar values
    float currentHp = (float)playerHealthRef->GetCurrentHealth();
    float maxHp = 100.0f; 

    // --- HEALTH BAR UI ---
    Rectangle healthBarRect = { 20.0f, 100.0f, 200.0f, 24.0f };
    char healthText[32];
    sprintf(healthText, "HP: %.0f / %.0f", currentHp, maxHp);

    float healthBarHealth = currentHp;
    GuiProgressBar(healthBarRect, NULL, healthText, &healthBarHealth, 0.0f, maxHp);

    // --- HOTBAR UI ---
    float slotSize = 50.0f;
    float slotSpacing = 10.0f;
    float startX = (GetScreenWidth() - (hotbarSlots * slotSize + (hotbarSlots - 1) * slotSpacing)) / 2.0f;
    float startY = GetScreenHeight() - 80.0f;

    for (int i = 0; i < hotbarSlots; i++) {
        Rectangle slotRect = { startX + i * (slotSize + slotSpacing), startY, slotSize, slotSize };

        // Highlight the currently selected slot with a blue border
        if (i == selectedSlot) {
            DrawRectangleLinesEx(slotRect, 3, BLUE);
        }

        char slotLabel[8];
        sprintf(slotLabel, "[%d]", i + 1);

        if (GuiButton(slotRect, slotLabel)) {
            selectedSlot = i;
        }
    }
}