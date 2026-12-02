#pragma once

#include "Player.h"
#include "World.h"

namespace SaveSystem {

	bool Save(const World& world, const Player& player);
	bool Load(World& world, Player& player);
	void MovePlayerOutOfTiles(World& world, Player& player);
}