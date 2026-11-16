#pragma once

#include <raylib.h>
#include "Inventory.h"

class Player {
public:
	float speed = 500.0f;
	void Update(float dt);
	void Initialize(Vector2 spawnpoint, Vector2 size, Color colour);
	Vector2 playerPos;
	Vector2 playerSize;
	Color playerColour;
	Inventory inv;
	
	int CurrentInventoryIndex = 0;

private:


};