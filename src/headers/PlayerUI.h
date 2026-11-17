#pragma once
#include "raylib.h"
#include "headers/Health.h" 

// Forward declaration of the Health class
class Health;

class PlayerUI {
private:
    Health* playerHealthRef;    // Pointer to Health class
    int selectedSlot;
    int hotbarSlots;

public:
    // Accept a pointer to your Health instance
    PlayerUI(Health* healthPtr, int slots = 5);

    void Update();
    void DrawUI();

    int GetSelectedSlot() const { return selectedSlot; }
};



