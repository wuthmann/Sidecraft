#include "headers/PlayerUI.h"
#include <algorithm>
#include <cstdio>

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

	if (pickaxeTexture.id > 0) {
		UnloadTexture(pickaxeTexture);
		pickaxeTexture = Texture2D{ 0 };
	}

	if (swordTexture.id > 0) {
		UnloadTexture(swordTexture);
		swordTexture = Texture2D{ 0 };
	}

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
    if (rawId == 21) return "Sword";

    if (rawId < (int)BlockID::BLOCK_COUNT) {
        BlockID id = static_cast<BlockID>(rawId);
        // Use BlockInfo to get the display name for the block/fall back to generic label if empty
        const char* blockName = GetBlockInfo(id).name;
        return (blockName != nullptr && blockName[0] != '\0') ? blockName : "Block";
    }
	return "Item";
}

void PlayerUI::LoadBlockTextures() {

	if (FileExists("assets/items/pickaxe.png")) {
		pickaxeTexture = LoadTexture("assets/items/pickaxe.png");
		SetTextureFilter(pickaxeTexture, TEXTURE_FILTER_POINT);
	}

	if (FileExists("assets/items/sword.png")) {
		swordTexture = LoadTexture("assets/items/sword.png");
		SetTextureFilter(swordTexture, TEXTURE_FILTER_POINT);
	}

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

    if (IsKeyPressed(KEY_R)) {
        showTileHighlight = !showTileHighlight;
    }

	if (feedbackTimer > 0.0f) {
		feedbackTimer -= GetFrameTime();
		if (feedbackTimer <= 0.0f) {
			feedbackMessage.clear();
		}
	}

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
        int rawId = 0;
        int count = 0;

        if (playerInventoryRef) {
            int rawId = playerInventoryRef->ItemAtIndex(i);
            count = playerInventoryRef->QuantityAtIndex(i);
            if (count > 0 && rawId > 0 && rawId < (int)BlockID::BLOCK_COUNT) {
                id = static_cast<BlockID>(rawId);
            }
        }
        else {
            rawId = static_cast<int>(inventorySlots[i].blockId);
            count = inventorySlots[i].count;
        }

        bool hasBlock = (id != BlockID::Air && count > 0);
        bool isBlock = (rawId > 0 && rawId < (int)BlockID::BLOCK_COUNT && count >0);
		bool isTool = ((rawId == 20 || rawId == 21) && count > 0);
		bool hasItem = hasBlock || isTool;

        char slotLabel[8] = "";
        if (!hasItem) {
            sprintf(slotLabel, "%d", (i + 1) % 10);
        }

        if (GuiButton(slotRect, slotLabel)) {
            selectedSlot = i;
        }

        if (hasItem) {
            float padding = 8.0f;
            Rectangle destRect = {
                slotRect.x + padding,
                slotRect.y + padding,
                slotRect.width - (padding * 2.0f),
                slotRect.height - (padding * 2.0f)
            };

            if (rawId == 20 && pickaxeTexture.id > 0) {
                Rectangle src = { 0.0f, 0.0f, (float)pickaxeTexture.width, (float)pickaxeTexture.height };
                DrawTexturePro(pickaxeTexture, src, destRect, { 0.0f, 0.0f }, 0.0f, WHITE);
            } else if (rawId == 21 && swordTexture.id > 0) {
                Rectangle src = { 0.0f, 0.0f, (float)swordTexture.width, (float)swordTexture.height };
                DrawTexturePro(swordTexture, src, destRect, { 0.0f, 0.0f }, 0.0f, WHITE);
            }
            else if (isBlock) {
                BlockID id = static_cast<BlockID>(rawId);
                Texture2D tex = blockTextures[(int)id];
                if (tex.id > 0) {
                    float tileW = (float)tex.width / 3.0f;
                    Rectangle sourceRect = { 0.0f, 0.0f, tileW, tileW };
                    DrawTexturePro(tex, sourceRect, destRect, { 0.0f, 0.0f }, 0.0f, WHITE);
                }
                else {
                    DrawRectangleRec(destRect, GetBlockInfo(id).colour);
                }
            }

			if (count > 1) {
				char countText[8];
				sprintf(countText, "%d", count);
				DrawText(countText, (int)(slotRect.x + slotSize - 16), (int)(slotRect.y + slotSize - 16), 14, WHITE);
			}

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

// --- BLOCK HIGHLIGHT ---

void PlayerUI::ShowFeedback(const std::string& msg, float duration) {
    feedbackMessage = msg;
    feedbackTimer = duration;
}

void PlayerUI::DrawFeedbackMessage() {
    if (feedbackTimer <= 0.0f || feedbackMessage.empty()) return;

    int fontSize = 22;
    int textWidth = MeasureText(feedbackMessage.c_str(), fontSize);
    int textX = (GetScreenWidth() - textWidth) / 2;
    int textY = GetScreenHeight() - 150;

    DrawRectangle(textX - 12, textY - 6, textWidth + 24, fontSize + 12, Color{ 0, 0, 0, 220 });
    DrawRectangleLines(textX - 12, textY - 6, textWidth + 24, fontSize + 12, GOLD);
    DrawText(feedbackMessage.c_str(), textX, textY, fontSize, GOLD);
}

void PlayerUI::DrawTileHighlight(const Player& player, const World& world, const GameCamera&,
    int tileX, int tileY, bool inRange, bool hasAdjacent, int tileSize) const {
    
	if (!showTileHighlight) return;
	

	if (world.IsOutSideBounds(tileX, tileY)) {
		return;
	}
    
	BlockID hoveredBlock = world.GetTile(tileX, tileY);
	int selectedItemId = player.inv.ItemAtIndex(player.currentInventoryIndex);

        Rectangle tileRect = {
        static_cast<float>(tileX * tileSize),
        static_cast<float>(tileY * tileSize),
        static_cast<float>(tileSize),
        static_cast<float>(tileSize)
        };

        bool overlapsPlayer = CheckCollisionRecs(tileRect, player.GetRect());

            Color outlineColor = Fade(RED, 0.55f);
            Color fillColor = Fade(RED, 0.10f);

            if (inRange) {
                if (hoveredBlock != BlockID::Air && GetBlockInfo(hoveredBlock).canBreak) {
                    if (GetBlockInfo(hoveredBlock).requiresPickaxe && selectedItemId != 20) {
                        outlineColor = ORANGE;
                        fillColor = Fade(ORANGE, 0.15f);
                    }
                    else {
                        outlineColor = GREEN;
                        fillColor = Fade(GREEN, 0.15f);
                    }
                } 
                else if (hoveredBlock == BlockID::Air && hasAdjacent) {
                    if (overlapsPlayer) {
                        outlineColor = RED;
                        fillColor = Fade(RED, 0.20f);
                    }
                    else {
                        outlineColor = SKYBLUE;
                        fillColor = Fade(SKYBLUE, 0.12f);
                    }
                }
                else {
                    return;
                }
            }
            else if (hoveredBlock == BlockID::Air) {
                return;
            }

            DrawRectangleRec(tileRect, fillColor);
            DrawRectangleLinesEx(tileRect, 2.0f, outlineColor);
        }