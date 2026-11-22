
#include <cmath>

#include "headers/Background.h"
#include "headers/World.h"

void Background::LoadTextures()
{

	forestLayers[0] = LoadTexture("assets/background/FBackground_0.png");
	forestLayers[1] = LoadTexture("assets/background/FBackground_1.png");
	forestLayers[2] = LoadTexture("assets/background/FBackground_2.png");
	forestLayers[3] = LoadTexture("assets/background/FBackground_3.png");
	forestLayers[4] = LoadTexture("assets/background/FBackground_4.png");

	stoneBackground = LoadTexture("assets/background/SBackground_0.png");

}

void Background::Render(GameCamera& camera) const
{
	//https://www.raylib.com/examples/textures/loader.html?name=textures_background_scrolling

	Vector2 camPos = camera.GetCamera().target;
	float zoom = camera.GetZoom() / 2;

	float screenW = GetScreenWidth();
	float screenH = GetScreenHeight();


	// if we're deep enough underground -> SWAP!
	bool underground = camPos.y > (SURFACE_BASE + DIRT_DEPTH + 5) * TILE_SIZE;

	if (underground) {

		float scale = 4.0f; //image is tiny tiny
		float width = stoneBackground.width * scale;
		float height = stoneBackground.height * scale;

		for (float x = 0; x < screenW; x += width) {
			for (float y = 0; y < screenH; y += height) {
				// just repeat the stone texture to fill the screen no scrolling needed
				DrawTextureEx(stoneBackground, Vector2(x, y), 0.0f, scale, WHITE);
			}
		}

	}
	else {

		float scale = screenH / forestLayers[4].height; //tallest layer fills screen

		for (int i = 0; i < 5; i++) {

			const Texture2D& layer = forestLayers[i];
			float width = layer.width * scale;
			float y = screenH - layer.height * scale; //stick to bottom of screen

			//far layers scroll slow an close layers scroll fast ( 0.1 TO 0.7 )
			float speed = 0.1f + i * 0.15f;

			//slide the layer left as the camera moves right
			//fmodf is the remainder after dividing SO move it back to 0 after one full image width has passed
			float scrolling = -fmodf(camPos.x * speed * zoom, width);

			//draw image twice so there are no gaps
			DrawTextureEx(layer, Vector2(scrolling, y), 0.0f, scale, WHITE);
			DrawTextureEx(layer, Vector2(scrolling + width, y), 0.0f, scale, WHITE);
		}


	}

}
