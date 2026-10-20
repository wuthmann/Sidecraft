#pragma once

#include <raylib.h>

class Player {
public:
	float speed = 500.0f;
	void Update(float dt);
	void Initialize(Vector2 spawnpoint);
	Vector2 playerPos;

private:


};