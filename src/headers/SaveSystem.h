#pragma once

#include "Player.h"
#include "World.h"
#include "Mob.h"
#include "Health.h"

namespace SaveSystem {

	bool Save(const World& world, const Player& player, const Health& health, const std::vector<std::unique_ptr<Mob>>& mobs);
	bool Load(World& world, Player& player, Health& health, std::vector<std::unique_ptr<Mob>>& mobs);
	void MovePlayerOutOfTiles(World& world, Player& player);
}