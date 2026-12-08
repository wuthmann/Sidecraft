#include "headers/MiniBoss.h"
#include <raylib.h>


void MiniBoss::Update(float dt, const World& world, const Player& player) {

	//TODO walk towards player
	Rectangle playerRect = player.GetRect();

	if (playerRect.x < rect.x) {
		vel.x = -speed;
		facingRight = false;

	}
	else if (playerRect.x > rect.x) {
		vel.x = speed;
		facingRight = true;
	}

	//collision x and chase the player
	rect.x += vel.x * dt;
	if (world.CollidesWith(rect)) {
		rect.x -= vel.x * dt;
		//jumping could be WAYYYY better but it works for now
		rect.y -= 20;
	}

	//collision y
	rect.y += vel.y * dt;
	if (world.CollidesWith(rect)) {
		rect.y -= vel.y * dt;
		vel.y = 0;
	}

	//grav taken from Mob.cpp
	vel.y += gravity * dt;

	//walking frames taken from Mob.cpp
	animTimer += dt;

	if (animTimer > 0.25f) {

		frameIndex++;

		if (frameIndex > walkFrameEnd) {

			frameIndex = walkFrameStart;

		}

		animTimer = 0.0f;

	}

}




//
//
//
//
//
//void mob() {
//
//}
//void attack() {
//	//attack player
//}
