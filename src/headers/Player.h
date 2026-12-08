#pragma once

#include <raylib.h>
#include "Inventory.h"
#include "World.h"

class Player {

private:

	Rectangle rect = { 0, 0, 14, 40 }; //a rectangle holds a pos AND a size! 1.5tiles x 3 tiles but still deciding 14,40 is pretty nice

	bool facingRight = true;
	Color colour = RED;

	float speed = 150.0f;
	Vector2 vel = { 0, 0 };

	float gravity = 2000.0f;
	float jumpSpeed = 500.0f;
	bool onGround = false;

	Texture2D sprite = {};
	int frameIndex = 0;
	float animTimer = 0.0f;

	//tools
	Texture2D pickaxeSprite = {};
	Texture2D swordSprite = {};
	float swingTimer = 0.0f;

	//attack
	bool attacking = false;
	float attackRange = 20.0f; //how far infront
	float hitTimer = 0.0f; //red flash


public:

	void Initialize(Vector2 spawnPoint);
	void Update(float dt, const World& world);
	void Render() const;

	Vector2 GetCenter() const;
	Rectangle GetRect() const;
	Vector2 GetMousePosition() const;
	Vector2 GetMouseWorldPosition(const GameCamera& camera) const;
	Vector2 GetMouseTilePosition(const GameCamera& camera) const;
	BlockID GetMouseTile(const World& world, const GameCamera& camera) const;

	Rectangle GetAttackRect() const;
	void SetPosition(Vector2 position);
	void TakeHit();

	Inventory inv;
	int currentInventoryIndex = 0;

	bool justAttacked = false;
	int attackDamage = 5;
	bool hasArmour = false;



};