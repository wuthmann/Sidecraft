#include "headers/World.h"
#include "headers/FastNoiseLite.h"

#include <iostream>

using namespace std;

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

	PlaceTrees();

}

void World::PlaceTrees() {
	const int MIN_TRUNK_HEIGHT = 8;
	const int MAX_TRUNK_HEIGHT = 10;
	const int LEAF_RADIUS = 4;					// radius of the leaf circle in tiles
	const int MIN_GAP = LEAF_RADIUS * 2 + 4;   // tiles between trees

	// Skip the first and last few columns so leaf circles never reach outside the world.
	for (int tileX = LEAF_RADIUS; tileX < WORLD_WIDTH - LEAF_RADIUS; tileX++) {

		// 30% chance of a tree at this column.
		if (rand() % 100 >= 30) {
			//cout << "Supposed to spawn but chance killed it" << endl;
			continue;
		}

		int surfaceY = FindSurfaceY(tileX);

		// TRUNK 
		int trunkHeight = MIN_TRUNK_HEIGHT + (rand() % (MAX_TRUNK_HEIGHT - MIN_TRUNK_HEIGHT + 1));
		int trunkTopY = surfaceY - trunkHeight;

		for (int ty = surfaceY - 1; ty >= trunkTopY; ty--) {
			SetTile(tileX, ty, BlockID::Wood);
		}


		// LEAVES center one tile above the trunk top
		int leafCenterY = trunkTopY - 1;

		for (int dy = -LEAF_RADIUS; dy <= LEAF_RADIUS; dy++) {
			for (int dx = -LEAF_RADIUS; dx <= LEAF_RADIUS; dx++) {

				// Skip tiles outside the circle.
				if (dx * dx + dy * dy > LEAF_RADIUS * LEAF_RADIUS) {
					continue;
				}

				int lx = tileX + dx;
				int ly = leafCenterY + dy;

				if (GetTile(lx, ly) == BlockID::Air) {
					SetTile(lx, ly, BlockID::Leaf);
				}
			}
		}

		// Space the trees properly -> two trees cant be too close to together
		tileX += MIN_GAP;
	}
}


int World::FindSurfaceY(int x) const {

	// Scan downward from the top of the world (high tileY = sky in OpenGL y-up space)
	// until we hit the first solid tile. Return that tile's Y coordinate
	for (int y = 0; y < WORLD_HEIGHT; y++) {
		if (GetTile(x, y) != BlockID::Air) {
			return y;
		}
	}

	// Fallback: the whole column is air, return the bottom of the world
	return 0;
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

			//DrawRectangle(x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE, GetBlockInfo(id).colour);

			Texture2D blockTexSheet = blockTextures[(int)id];

			if (blockTexSheet.id == 0) {
				//regular drawing rects
				DrawRectangle(x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE, GetBlockInfo(id).colour);
			}

			//old shader code... raylib can just use a rectangle!
			int row = 0;
			if (GetTile(x, y - 1) != BlockID::Air) row += 1; //above
			if (GetTile(x, y + 1) != BlockID::Air) row += 2; //below
			if (GetTile(x - 1, y) != BlockID::Air) row += 4; //left
			if (GetTile(x + 1, y) != BlockID::Air) row += 8; //right
			int variant = abs((x * 31) ^ (y * 37)) % 3; // XOR scrambles it better (we have 3 variants)
			Rectangle tileRect((float)(variant * TILE_SIZE), (float)(row * TILE_SIZE), TILE_SIZE, TILE_SIZE); //which 16x16 square are we extracting from the sheet
			Vector2 tilePos((float)(x * TILE_SIZE), (float)(y * TILE_SIZE));
			DrawTextureRec(blockTexSheet, tileRect, tilePos, WHITE);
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

bool World::IsSolid(int x, int y) const
{
	return GetBlockInfo(GetTile(x, y)).collisionEnabled;
}

bool World::CollidesWith(Rectangle rect) const
{
	//pixel pos div tile size gives tile pos
	//check tile top left all the way to the bottom right of player

	int left = (int)(rect.x / TILE_SIZE);
	int right = (int)((rect.x + rect.width - 1) / TILE_SIZE);
	int top = (int)(rect.y / TILE_SIZE);
	int bottom = (int)((rect.y + rect.height - 1) / TILE_SIZE);

	for (int y = top; y <= bottom; y++) {

		for (int x = left; x <= right; x++) {

			if (IsSolid(x, y)) {

				return true;

			}

		}

	}

	return false;

}

void World::LoadTextures()
{
	//for all blocks try an load their texture!
	for (int i = 0; i < (int)BlockID::BLOCK_COUNT; i++) {

		const char* path = GetBlockInfo((BlockID)i).texturePath;

		if (path != nullptr) {

			blockTextures[i] = LoadTexture(path);

		}
	}
}
