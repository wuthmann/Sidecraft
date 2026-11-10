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

	FastNoiseLite caveNoise;
	caveNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
	caveNoise.SetSeed(seed + 1);
	caveNoise.SetFrequency(0.04f);

	FastNoiseLite coalNoise;
	coalNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
	coalNoise.SetSeed(seed + 2);
	coalNoise.SetFrequency(0.08f);

	FastNoiseLite ironNoise;
	ironNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
	ironNoise.SetSeed(seed + 3);
	ironNoise.SetFrequency(0.06f);

	FastNoiseLite diamondNoise;
	diamondNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
	diamondNoise.SetSeed(seed + 4);
	diamondNoise.SetFrequency(0.1f);

	for (int x = 0; x < WORLD_WIDTH; x++) {

		float noiseValue = surfaceNoise.GetNoise((float)x, 0.0f); //1D crawl
		int surfaceY = SURFACE_BASE + (int)(noiseValue * SURFACE_VARIATION); //noise value is between -1 to 1
		int stoneY = surfaceY + DIRT_DEPTH; //first stone block in this column

		for (int y = 0; y < WORLD_HEIGHT; y++) {

			// y = 0 is the TOP of world
			if (y < surfaceY) {
				SetTile(x, y, BlockID::Air);
				continue;
			}

			if (y < stoneY) {
				SetTile(x, y, BlockID::Dirt);
				continue;
			}

			// noise is close to 0 along thin winding lines = tunnels
			float caveNoiseValue = caveNoise.GetNoise((float)x, (float)y);
			bool caveFound = std::fabs(caveNoiseValue) < CAVE_TUBE_THICKNESS;
			bool deepEnough = y >= stoneY + CAVE_START_DEPTH;

			if (caveFound && deepEnough) {
				SetTile(x, y, BlockID::Air);
				continue;
			}

			// bottom third of the stone in this column
			bool deepestLayer = (y - stoneY) >= (WORLD_HEIGHT - stoneY) * 2 / 3;

			// rarest ore gets checked first so it wins any overlap
			if (deepestLayer && diamondNoise.GetNoise((float)x, (float)y) > DIAMOND_RARITY) {
				SetTile(x, y, BlockID::Diamond);
			}
			else if (ironNoise.GetNoise((float)x, (float)y) > IRON_RARITY) {
				SetTile(x, y, BlockID::Iron);
			}
			else if (coalNoise.GetNoise((float)x, (float)y) > COAL_RARITY) {
				SetTile(x, y, BlockID::Coal);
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
