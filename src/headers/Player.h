#pragma once

#include <raylib.h>
#include "Inventory.h"

class Player {
public:
	float speed = 500.0f;
	void Update(float dt);
	void Initialize(Vector2 spawnpoint);
	Vector2 playerPos;

	Inventory inv;
	int CurrentInventoryIndex = 0;

private:


};