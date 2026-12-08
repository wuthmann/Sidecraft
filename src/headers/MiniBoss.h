#pragma once
#include <raylib.h>
#include "Mob.h"
#include "Player.h"		

class MiniBoss : public Mob {
public:
	void Update(float dt, const World& world, const Player& player) override;
	void mob();
	/*void attack();*/
	
};