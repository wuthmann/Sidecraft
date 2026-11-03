#include "headers/World.h"
#include "headers/FastNoiseLite.h"

World::World()
{

	for (int i = 0; i < WORLD_TOTAL_BLOCKS; i++) {
		world[i] = BlockID::Air;
	}

}

void World::GenerateWorld(int seed)
{

	FastNoiseLite surfaceNoise;
	surfaceNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
	surfaceNoise.SetSeed(seed);
	surfaceNoise.SetFrequency(0.02f); // smooth hills when low and bumpy hills when high

	for (int x = 0; x < WORLD_WIDTH; x++) {

		float noiseValue = surfaceNoise.GetNoise((float)x, 0.0f); //1D crawl
		int surfaceY = SURFACE_BASE + (int)(noiseValue * SURFACE_VARIATION); //noise value is between -1 to 1

		for (int y = 0; y < WORLD_HEIGHT; y++) {

			// y = 0 is the TOP of world
			// fill the rest of the column now with appropriate block
			if (y < surfaceY) {
				SetTile(x, y, BlockID::Air);
			}
			else if (y < surfaceY + DIRT_DEPTH) {
				SetTile(x, y, BlockID::Dirt);
			}
			else {
				SetTile(x, y, BlockID::Stone);
			}
		}
	}

}

void World::Render(GameCamera& camera) const
{

	Vector2 screenTopLeft = { 0, 0 };
	Vector2 screenBottomRight = { (float)GetScreenWidth(), (float)GetScreenHeight() };

	// screen space to world space... what is our camera currently viewing
	Vector2 worldTopLeft = GetScreenToWorld2D(screenTopLeft, camera.GetCamera());
	Vector2 worldBottomRight = GetScreenToWorld2D(screenBottomRight, camera.GetCamera());


	//  world space to tile coordinates
	int minX = (int)(worldTopLeft.x / TILE_SIZE);
	int minY = (int)(worldTopLeft.y / TILE_SIZE);
	int maxX = (int)(worldBottomRight.x / TILE_SIZE);
	int maxY = (int)(worldBottomRight.y / TILE_SIZE);

	// if the camera is on an edge, just set it to 0
	if (minX < 0) { minX = 0; }
	if (minY < 0) { minY = 0; }
	if (maxX >= WORLD_WIDTH) { maxX = WORLD_WIDTH - 1; }
	if (maxY >= WORLD_HEIGHT)  { maxY = WORLD_HEIGHT - 1; }

	// only draw what our camera can see
	for (int y = minY; y <= maxY; y++) {
		for (int x = minX; x <= maxX; x++) {

			BlockID id = world[y * WORLD_WIDTH + x];
			if (id == BlockID::Air) continue; //nothing to do for air

			DrawRectangle(x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE, GetBlockInfo(id).colour);
		}
	}
	


}

bool World::IsOutSideBounds(int x, int y) const
{
	return (x < 0 || x >= WORLD_WIDTH || y < 0 || y >= WORLD_HEIGHT);
}

BlockID World::GetTile(int x, int y) const
{
	if (IsOutSideBounds(x, y)) { return BlockID::Air; }

	return world[y * WORLD_WIDTH + x];
	
}

void World::SetTile(int x, int y, BlockID id)
{
	if (IsOutSideBounds(x,y)) { return; }

	world[y * WORLD_WIDTH + x] = id;

}

//theoretical setup for block destruction
//getTile(x,y) -> BlockID
//add to inventory
//setTile(x,y,BlockID::Air)

//theoretical setup for block placement
//if (getTile(x,y) == BlockID::Air) && currently selected item == block{
//setTile(x,y,currently selected item)
//remove from inventory