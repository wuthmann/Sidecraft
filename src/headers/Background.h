#pragma once

#include <raylib.h>
#include "GameCamera.h"

class Background {

public:

	void LoadTextures();
	void Render(GameCamera& camera) const;

private:
	Texture2D forestLayers[5]; //5 background textures for forest
	Texture2D stoneBackground;

};


