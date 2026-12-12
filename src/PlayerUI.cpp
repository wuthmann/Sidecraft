#include "headers/PlayerUI.h"
#include "headers/Inventory.h"
#include <algorithm>
#include <cstdio>
#include <raylib.h>

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

PlayerUI::PlayerUI(Health* healthPtr, Inventory* inventoryPtr, int slots)
    : playerHealthRef(healthPtr), 
    playerInventoryRef(inventoryPtr), 
    selectedSlot(0), 
    lastSelectedSlot(-1),
    hotbarSlots(slots),
    labelTimer(0.0f)
{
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

const char* PlayerUI::GetItemDisplayName(int rawId) {
    if (rawId <= 0) return "";
    if (rawId == 20) return "Pickaxe";

    if (rawId < (int)BlockID::BLOCK_COUNT) {
		BlockID id = static_cast<BlockID>(rawId);
		// Use BlockInfo to get the display name for the block/fall back to generic label if empty
        const char* blockName = GetBlockInfo(id).name;
        if (blockName != nullptr && blockName[0] != '\0') {
            return blockName;
        }
        return "Block";
	}
	return "Item";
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

    // Test health increase/decrease with Up and Down arrow keys
    if (playerHealthRef) {
        if (IsKeyPressed(KEY_UP)) {
            playerHealthRef->Heal(10);
        }
        if (IsKeyPressed(KEY_DOWN)) {
            playerHealthRef->TakeDamage(10);
        }
    }
}

void PlayerUI::DrawUI() {
    if (!playerHealthRef) return;

    // --- HEALTH BAR UI ---
    float currentHp = (float)playerHealthRef->GetCurrentHealth();
    float maxHp = (float)playerHealthRef->GetMaxHealth();
    if (maxHp <= 0.0f) {
        maxHp = 100.0f;
    }
    currentHp = std::clamp(currentHp, 0.0f, maxHp);

    Rectangle healthBarRect = { 20.0f, 80.0f, 320.0f, 36.0f };
    float hpRatio = currentHp / maxHp;

    // Dark red background + bright red fill + crisp border
    DrawRectangleRec(healthBarRect, Color{ 60, 10, 10, 255 });
    Rectangle fillRect = {
        healthBarRect.x,
        healthBarRect.y,
        healthBarRect.width * hpRatio,
        healthBarRect.height
    };
    DrawRectangleRec(fillRect, RED);
    DrawRectangleLinesEx(healthBarRect, 3.0f, MAROON);

    char healthText[32];
    sprintf(healthText, "HP: %.0f / %.0f", currentHp, maxHp);
    int fontSize = 20;
    int textWidth = MeasureText(healthText, fontSize);
    int textX = (int)(healthBarRect.x + (healthBarRect.width - textWidth) / 2.0f);
    int textY = (int)(healthBarRect.y + (healthBarRect.height - fontSize) / 2.0f);
    DrawText(healthText, textX + 1, textY + 1, fontSize, BLACK);
    DrawText(healthText, textX, textY, fontSize, WHITE);

    // --- HOTBAR UI ---
    float slotSize = 50.0f;
    float slotSpacing = 10.0f;
    float startX = (GetScreenWidth() - (hotbarSlots * slotSize + (hotbarSlots - 1) * slotSpacing)) / 2.0f;
    float startY = GetScreenHeight() - 80.0f;

    for (int i = 0; i < hotbarSlots; i++) {
        Rectangle slotRect = { startX + i * (slotSize + slotSpacing), startY, slotSize, slotSize };

        BlockID id = BlockID::Air;
        int count = 0;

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
                float tileW = (float)tex.width / 3.0f;
                float tileH = tileW;
                Rectangle sourceRect = { 0.0f, 0.0f, tileW, tileH };
                DrawTexturePro(tex, sourceRect, destRect, { 0.0f, 0.0f }, 0.0f, WHITE);
            }
            else {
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

    // --- ITEM LABEL DISPLAY ---
    int selectedRawId = 0;
    int selectedCount = 0;

    if (playerInventoryRef) {
        selectedRawId = playerInventoryRef->ItemAtIndex(selectedSlot);
        selectedCount = playerInventoryRef->QuantityAtIndex(selectedSlot);
    }
    else {
        selectedRawId = static_cast<int>(inventorySlots[selectedSlot].blockId);
        selectedCount = inventorySlots[selectedSlot].count;
    }

    if (selectedRawId > 0 && selectedCount > 0) {
        const char* itemName = (selectedRawId == 20)
            ? "Pickaxe"
            : (selectedRawId < (int)BlockID::BLOCK_COUNT ? GetBlockInfo(static_cast<BlockID>(selectedRawId)).name : "Item");

        if (itemName != nullptr && itemName[0] != '\0') {
            int labelFontSize = 20;
            int labelWidth = MeasureText(itemName, labelFontSize);
            int labelX = (GetScreenWidth() - labelWidth) / 2;
            int labelY = (int)(startY - 34.0f);

            DrawRectangle(labelX - 10, labelY - 4, labelWidth + 20, labelFontSize + 8, Fade(BLACK, 0.65f));
            DrawText(itemName, labelX, labelY, labelFontSize, WHITE);
        }

    }
}