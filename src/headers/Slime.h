#pragma once
#include <raylib.h>
#include "Mob.h"
#include "Player.h"		

class Slime : public Mob {
public:

	float jumpTimer = 2.0f;
	bool onGround = false;

	Slime();
	void Update(float dt, const World& world, const Player& player) override;
};