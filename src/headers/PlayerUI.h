#pragma once
#include <vector>
#include "raylib.h"
#include "headers/Health.h"
#include "headers/Block.h"
#include "headers/Inventory.h"
#include "headers/World.h"
#include "headers/player.h"


// Forward declarations
class Health;
class Inventory;
class World;
class GameCamera;
class Player;

struct HotbarItem {
    BlockID blockId = BlockID::Air;
    int count = 0;
};

class PlayerUI {
private:
    Health* playerHealthRef; // pointers
    Inventory* playerInventoryRef;
    int selectedSlot;
    int hotbarSlots;
	int lastSelectedSlot;
    float labelTimer;

    std::string feedbackMessage;
    float feedbackTimer = 0.0f;
	bool showTileHighlight = true;

    std::vector<HotbarItem> inventorySlots;
    std::vector<Texture2D> blockTextures;
    Texture2D pickaxeTexture{ 0 };
	Texture2D swordTexture{ 0 };

	const char* GetItemDisplayName(int rawId);
	void DrawFeedbackMessage();

public:
    PlayerUI(Health* healthPtr, Inventory* inventoryPtr, int slots = 8);
    ~PlayerUI();

    void LoadBlockTextures();
    void Update();
    void DrawUI();

	void ShowFeedback(const std::string& msg, float duration = 1.8f);
    // In PlayerUI.h:
    void DrawTileHighlight(const Player& player, const World& world, const GameCamera& camera,
        int tileX, int tileY, bool inRange, bool hasAdjacent, int tileSize) const;

    void SetSlotBlock(int slotIndex, BlockID id, int count = 1);
    void ClearSlot(int slotIndex);

    int GetSelectedSlot() const { return selectedSlot; }
    void SetSelectedSlot(int slot);
    BlockID GetSelectedBlock() const;
};



