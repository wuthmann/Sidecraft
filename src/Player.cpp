#include <raylib.h>
#include "headers/Player.h"



void Player::Initialize(Vector2 spawnpoint = Vector2(0, 0), Vector2 size = Vector2(50, 50), Color colour = RED) {
	
		playerPos = spawnpoint;
		playerSize = size;
		playerColour = colour;
	}


void Player::Update(float dt) {
	float gravity = 9.81f;
	float move = speed * dt;

	if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) playerPos.x -= move;
	if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) playerPos.x += move;

	//will need later for jumping 
	if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) playerPos.y -= move;
	if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) playerPos.y += move;
}