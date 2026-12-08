#include "headers/PlayerUI.h"
#include "headers/Inventory.h" // Adjust path if Inventory.h is in a different folder
#include <cstdio>
#include <raylib.h>

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

PlayerUI::PlayerUI(Health* healthPtr, Inventory* inventoryPtr, int slots)
    : playerHealthRef(healthPtr), playerInventoryRef(inventoryPtr), selectedSlot(0), hotbarSlots(slots) {
    inventorySlots.resize(slots);
    blockTextures.resize((int)BlockID::BLOCK_COUNT, Texture2D{ 0 });
}

PlayerUI::~PlayerUI() {
    for (Texture2D& tex : blockTextures) {
        if (tex.id > 0) {
            UnloadTexture(tex);
            tex = Texture2D{ 0 };
        }
    }
}

void PlayerUI::LoadBlockTextures() {
    for (int i = 0; i < (int)BlockID::BLOCK_COUNT; i++) {
        const char* path = BLOCKS[i].texturePath;
        if (path != nullptr && FileExists(path)) {
            Texture2D tex = LoadTexture(path);
            SetTextureFilter(tex, TEXTURE_FILTER_POINT);
            blockTextures[i] = tex;
        }
    }
}

void PlayerUI::SetSlotBlock(int slotIndex, BlockID id, int count) {
    if (slotIndex >= 0 && slotIndex < hotbarSlots) {
        if (id == BlockID::Air || count <= 0) {
            ClearSlot(slotIndex);
            return;
        }
        inventorySlots[slotIndex].blockId = id;
        inventorySlots[slotIndex].count = count;
    }
}

void PlayerUI::ClearSlot(int slotIndex) {
    if (slotIndex >= 0 && slotIndex < hotbarSlots) {
        inventorySlots[slotIndex].blockId = BlockID::Air;
        inventorySlots[slotIndex].count = 0;
    }
}

void PlayerUI::SetSelectedSlot(int slot) {
    if (slot >= 0 && slot < hotbarSlots) {
        selectedSlot = slot;
    }
}

BlockID PlayerUI::GetSelectedBlock() const {
    if (playerInventoryRef) {
        int rawId = playerInventoryRef->ItemAtIndex(selectedSlot);
        int qty = playerInventoryRef->QuantityAtIndex(selectedSlot);
        if (qty > 0 && rawId > 0 && rawId < (int)BlockID::BLOCK_COUNT) {
            return static_cast<BlockID>(rawId);
        }
        return BlockID::Air;
    }

    if (selectedSlot >= 0 && selectedSlot < hotbarSlots) {
        return inventorySlots[selectedSlot].blockId;
    }
    return BlockID::Air;
}

void PlayerUI::Update() {
    // Number keys 1-N select hotbar slots
    for (int i = 0; i < hotbarSlots; i++) {
        if (IsKeyPressed(KEY_ONE + i)) {
            selectedSlot = i;
        }
    }
}

void PlayerUI::DrawUI() {
    if (!playerHealthRef) return;

    // --- HEALTH BAR UI ---
    float currentHp = (float)playerHealthRef->GetCurrentHealth();
    float maxHp = 100.0f;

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

        BlockID id = BlockID::Air;
        int count = 0;

        // Pull live slot data from player.inv if linked; otherwise use manual SetSlotBlock slots
        if (playerInventoryRef) {
            int rawId = playerInventoryRef->ItemAtIndex(i);
            count = playerInventoryRef->QuantityAtIndex(i);
            if (count > 0 && rawId > 0 && rawId < (int)BlockID::BLOCK_COUNT) {
                id = static_cast<BlockID>(rawId);
            }
        }
        else {
            id = inventorySlots[i].blockId;
            count = inventorySlots[i].count;
        }

        bool hasBlock = (id != BlockID::Air && count > 0);

        char slotLabel[8] = "";
        if (!hasBlock) {
            sprintf(slotLabel, "%d", i + 1);
        }

        if (GuiButton(slotRect, slotLabel)) {
            selectedSlot = i;
        }

        if (hasBlock) {
            float padding = 8.0f;
            Rectangle destRect = {
                slotRect.x + padding,
                slotRect.y + padding,
                slotRect.width - (padding * 2.0f),
                slotRect.height - (padding * 2.0f)
            };

            Texture2D tex = blockTextures[(int)id];
            if (tex.id > 0) {
                // Top-left tile: width = tex.width / 3.0f, height = same size for a square block
                float tileW = (float)tex.width / 3.0f;
                float tileH = tileW;
                Rectangle sourceRect = { 0.0f, 0.0f, tileW, tileH };
                DrawTexturePro(tex, sourceRect, destRect, { 0.0f, 0.0f }, 0.0f, WHITE);
            }
            else {
                // If you see a solid color box here, the PNG didn't load from disk
                DrawRectangleRec(destRect, GetBlockInfo(id).colour);
            }

            if (count > 1) {
                char countText[8];
                sprintf(countText, "%d", count);
                DrawText(countText, (int)(slotRect.x + slotSize - 16), (int)(slotRect.y + slotSize - 16), 14, WHITE);
            }
        }

        if (i == selectedSlot) {
            DrawRectangleLinesEx(slotRect, 3, BLUE);
        }
    }
}