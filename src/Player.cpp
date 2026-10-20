#include <raylib.h>
#include "headers/Player.h"



void Player::Initialize(Vector2 spawnpoint)
{
	playerPos = spawnpoint;

}


void Player::Update(float dt) {

	float move = speed * dt;

	if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) playerPos.x -= move;
	if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) playerPos.x += move;

	//will need later for jumping 
	//if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) PlayerPosition.target.y -= move;
	//if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) PlayerPosition.target.y += move;
}