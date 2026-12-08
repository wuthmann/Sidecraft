#include "headers/Slime.h"

Slime::Slime()
{
	colour.r = GetRandomValue(55, 255); //too low was too dark
	colour.g = GetRandomValue(55, 255);
	colour.b = GetRandomValue(55, 255);
	colour.a = 255;
}

void Slime::Update(float dt, const World& world, const Player& player)
{
	Rectangle playerRect = player.GetRect();

	float distance = playerRect.x - rect.x;
	if (distance < 0) {
		distance = -1 * distance;
	}

	if (distance < 50 * TILE_SIZE) { //if youre far.... DO NADA
		//count down to the next hop
		jumpTimer -= dt;

		//ready to hop toward player
		if (onGround && jumpTimer <= 0) {

			if (playerRect.x < rect.x) {
				vel.x = -speed;
			}
			else {
				vel.x = speed;
			}

			//vel.y = -400.0f; //go up too
			vel.y = GetRandomValue(-300, -800);


			jumpTimer = GetRandomValue(10, 50) / 10.0f; //next hop in 1 - 5 seconds

		}

		//grav taken from Mob.cpp
		vel.y += gravity * dt;

		//collision x hit a wall = stop
		rect.x += vel.x * dt;
		if (world.CollidesWith(rect)) {
			rect.x -= vel.x * dt;
			//vel.x = 0; let them have x vel so they can jump over blocks
		}

		//collision y
		onGround = false;
		rect.y += vel.y * dt;
		if (world.CollidesWith(rect)) {
			rect.y -= vel.y * dt;

			if (vel.y > 0) {
				onGround = true;
				vel.x = 0; //landed stop sliding
			}
			vel.y = 0;
		}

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
