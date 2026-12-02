#include <cmath>
#include <raylib.h>
#include "headers/Player.h"


void Player::Initialize(Vector2 spawnPoint) {
	
	rect.x = spawnPoint.x;
	rect.y = spawnPoint.y - rect.height;

	sprite = LoadTexture("assets/player/Player_SpriteSheet.png");

}


void Player::Update(float dt, const World& world) {

	//Inventory selection inputs
	if (IsKeyDown(KEY_ONE)) {
		currentInventoryIndex = 0;
	}
	if (IsKeyDown(KEY_TWO)) {
		currentInventoryIndex = 1;
	}
	if (IsKeyDown(KEY_THREE)) {
		currentInventoryIndex = 2;
	}
	if (IsKeyDown(KEY_FOUR)) {
		currentInventoryIndex = 3;
	}
	if (IsKeyDown(KEY_FIVE)) {
		currentInventoryIndex = 4;
	}
	if (IsKeyDown(KEY_SIX)) {
		currentInventoryIndex = 5;
	}
	if (IsKeyDown(KEY_SEVEN)) {
		currentInventoryIndex = 6;
	}
	if (IsKeyDown(KEY_EIGHT)) {
		currentInventoryIndex = 7;
	}
	if (IsKeyDown(KEY_NINE)) {
		currentInventoryIndex = 8;
	}
	if (IsKeyDown(KEY_ZERO)) {
		currentInventoryIndex = 9;
	}


	justAttacked = IsKeyPressed(KEY_E);

	if (justAttacked) {
		attacking = true;
		frameIndex = 16;
		animTimer = 0.0f;
	}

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
	if (attacking) {

		animTimer += dt;

		if (animTimer > 0.1f) { //play each frame for 0.1 seconds
			frameIndex++;
			animTimer = 0.0f;

			if (frameIndex > 17) { //frame 17 and 18 for punch
				attacking = false;
				frameIndex = 0;
			}
		}

	}
	else if (!onGround) {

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

//mouse position inscreen space
Vector2 Player::GetMousePosition() const{
	return ::GetMousePosition();
}

//mouse position in world space
Vector2 Player::GetMouseWorldPosition(const GameCamera& camera) const{
	return GetScreenToWorld2D(GetMousePosition(), camera.GetCamera());
}

//mouse position in tile space
Vector2 Player::GetMouseTilePosition(const GameCamera& camera) const{
	Vector2 mouseWorldPosition = GetMouseWorldPosition(camera);
	return Vector2(std::floor(mouseWorldPosition.x / TILE_SIZE), std::floor(mouseWorldPosition.y / TILE_SIZE));
}

//returns block id of the tile the mouse is over, returns air out of bounds
BlockID Player::GetMouseTile(const World& world, const GameCamera& camera) const{
	Vector2 tilePosition = GetMouseTilePosition(camera);

	int tileX = static_cast<int>(tilePosition.x);
	int tileY = static_cast<int>(tilePosition.y);

	if (world.IsOutSideBounds(tileX, tileY)) {
		return BlockID::Air;
	}

	return world.GetTile(tileX, tileY);
}

Rectangle Player::GetAttackRect() const
{

	Rectangle attackRect = rect; //start with our hitbox

	attackRect.width = attackRange;

	if (facingRight) {

		attackRect.x = rect.x + rect.width;

	}
	else {

		attackRect.x = rect.x - attackRange;

	}

	return attackRect;
}

//set player position with no velocity (for loading saves)
void Player::SetPosition(Vector2 position) {
	rect.x = position.x;
	rect.y = position.y;
	vel = { 0.0f, 0.0f };
	onGround = true;
}
