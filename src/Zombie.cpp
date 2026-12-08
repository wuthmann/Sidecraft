#include "headers/Zombie.h"
#include <raylib.h>


void Zombie::Update(float dt, const World& world, const Player& player)  {
	
	Rectangle playerRect = player.GetRect();

	float distance = playerRect.x - rect.x;
	if (distance < 0) {
		distance = -1 * distance;
	}

	//only chase if player is within 35 block
	//theyre now in caves, no point moving
	if (distance < 50 * TILE_SIZE) {

		if (playerRect.x < rect.x) {
			vel.x = -speed;
			facingRight = false;
		}
		else if (playerRect.x > rect.x) {
			vel.x = speed;
			facingRight = true;
		}

		//collision x and turn around if we hit a 2 BLOCK HIGH wall
		rect.x += vel.x * dt;
		if (world.CollidesWith(rect)) {
			rect.x -= vel.x * dt;

			Rectangle stepUp = rect;
			stepUp.x += vel.x * dt;
			stepUp.y -= TILE_SIZE + 2;

			if (world.CollidesWith(stepUp) == false) {
				rect = stepUp;
			}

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
}
	









	void mob() {

	}
	void attack() {
		//attack player
	}
