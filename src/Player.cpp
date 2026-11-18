#include <raylib.h>
#include "headers/Player.h"


void Player::Initialize(Vector2 spawnPoint) {
	
	rect.x = spawnPoint.x;
	rect.y = spawnPoint.y - rect.height;

	sprite = LoadTexture("assets/player/Player_SpriteSheet.png");

}


void Player::Update(float dt, const World& world) {

	//if not pressing anything -> vel is (0,0)
	vel.x = 0;

	//vel x
	if (IsKeyDown(KEY_A)) {
		vel.x = -speed;
		facingRight = false;
	}
	if (IsKeyDown(KEY_D)) {
		vel.x = speed;
		facingRight = true;
	}

	if (IsKeyPressed(KEY_SPACE) && onGround) {
		vel.y = -jumpSpeed;
	}

	//vel y
	vel.y += gravity * dt;


	//move our rect by our vel
	//but if we collid w a wall stop
	rect.x += vel.x * dt;
	if (world.CollidesWith(rect)) {
		rect.x -= vel.x * dt; //undo the addition
	}


	onGround = false;

	//move our rect by our vel
	//but if we collid w a wall stop
	rect.y += vel.y * dt;
	if (world.CollidesWith(rect)) {
		rect.y -= vel.y * dt; //undo the addition

		if (vel.y > 0) {
			onGround = true;
		}
		vel.y = 0;
	}


	//ANIMATION
	if (!onGround) {

		frameIndex = 1;
		animTimer = 0.0f;

	}
	else {

		if (vel.x != 0) {

			animTimer += dt;

			if (animTimer > 0.08) {
				frameIndex++;
				if (frameIndex > 15) { //the last walk frame is 15 down on the sprite sheet
					frameIndex = 2;
				}
				animTimer = 0.0f;
			}

		}
		else {
			frameIndex = 0; //idle
			animTimer = 0.0f;
		}

	}

}

void Player::Render() const
{
	//DrawRectangleRec(rect, colour);
	
	//one lil sprite in the sprite sheet is 40x56
	Rectangle frameRect(0, (float)(frameIndex * 56), 40, 56);

	if (facingRight) {
		frameRect.width = -frameRect.width; //flip it
	}

	//centre the sprite on the hitbox w feet on the bottom of the hitbox
	Vector2 drawPos(rect.x + rect.width / 2 - 20, rect.y + rect.height - 54); //

	DrawTextureRec(sprite, frameRect, drawPos, WHITE);

}

Vector2 Player::GetCenter() const
{
	return Vector2(rect.x + rect.width / 2, rect.y + rect.height / 2);
}

Rectangle Player::GetRect() const
{
	return rect;
}
