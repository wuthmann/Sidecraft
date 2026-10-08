#include <cmath>
#include "headers/GameCamera.h"

GameCamera::GameCamera()
{
	camera.offset = Vector2();
	camera.target = Vector2();
	camera.rotation = 0.f;
	camera.zoom = 1.f;

	speed = 500.f;
	minZoom = 0.5f;
	maxZoom = 3.5f;

}

void GameCamera::Initialize(Vector2 PlayerPosition)
{
	camera.target = PlayerPosition;
	camera.offset = Vector2(GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f);
	camera.rotation = 0.0f;
	camera.zoom = 1.0f;
}

void GameCamera::Update(float dt) {
	
	//TODO: remove this as wont be needed after we have a player
	float move = speed * dt / camera.zoom;

	if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) camera.target.x -= move;
	if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) camera.target.x += move;
	if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) camera.target.y -= move;
	if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) camera.target.y += move;

	//prob just keep this:
	if (GetMouseWheelMove() != 0.0f){
		Zoom();
	}

}

void GameCamera::Follow(Vector2 PlayerPosition)
{
	camera.target = PlayerPosition;
}

void GameCamera::Zoom()
{
	camera.zoom = expf(logf(camera.zoom) + ((float)GetMouseWheelMove() * 0.1f));

	if (camera.zoom < minZoom) {
		camera.zoom = minZoom;
	}

	if (camera.zoom > maxZoom){
		camera.zoom = maxZoom;
	}
}

void GameCamera::BeginMode()
{
	BeginMode2D(camera);
}

void GameCamera::EndMode()
{
	EndMode2D();
}

Camera2D GameCamera::GetCamera() const
{
	return camera;
}

///camera.zoom = expf(logf(camera.zoom) + ((float)GetMouseWheelMove()*0.1f));
