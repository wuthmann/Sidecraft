#pragma once

#include <raylib.h>

class GameCamera {

public:

	GameCamera();

	void Initialize(Vector2 PlayerPosition);
	void Update(float dt);
	void Follow(Vector2 PlayerPosition);

	void Zoom();
	
	//the example called these so might as well
	void BeginMode();
	void EndMode();

	Camera2D GetCamera() const;

	float GetZoom() const;

private:
	
	Camera2D camera;
	float speed;
	float minZoom;
	float maxZoom;

};