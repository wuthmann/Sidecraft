#pragma once
#include <vector>
#include "raylib.h"
#include "headers/Health.h"
#include "headers/Block.h"

// Forward declarations
class Health;
class Inventory;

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

    std::vector<HotbarItem> inventorySlots;
    std::vector<Texture2D> blockTextures;

	const char* GetItemDisplayName(int rawId);

public:
    PlayerUI(Health* healthPtr, Inventory* inventoryPtr, int slots = 8);
    ~PlayerUI();

    void LoadBlockTextures();
    void Update();
    void DrawUI();
    void SetSlotBlock(int slotIndex, BlockID id, int count = 1);
    void ClearSlot(int slotIndex);

    int GetSelectedSlot() const { return selectedSlot; }
    void SetSelectedSlot(int slot);
    BlockID GetSelectedBlock() const;
};



