#pragma once

#include "Block.h"
#include "GameCamera.h"

const int WORLD_WIDTH = 1024; 
const int WORLD_HEIGHT = 256; 
const int TILE_SIZE = 16;
const int WORLD_TOTAL_BLOCKS = WORLD_WIDTH * WORLD_HEIGHT;

const int SURFACE_BASE = WORLD_HEIGHT / 2; //average ground lvl
const int SURFACE_VARIATION = 10; //High many blocks a hill can go up/down
const int DIRT_DEPTH = 5; //dirt layer thickness

const int CAVE_START_DEPTH = 5; //how many blocks into the stone caves can start
const float CAVE_TUBE_THICKNESS = 0.15f; //carve where |noise| < this, bigger = wider tunnels

//noise must be above these to spawn, higher = rarer
const float COAL_RARITY = 0.55f;
const float IRON_RARITY = 0.60f;
const float DIAMOND_RARITY = 0.55f;


class World {

public:

    World();

    void GenerateWorld(int seed);
    void PlaceTrees();
    int FindSurfaceY(int x) const;

    void Render(GameCamera& camera) const;

    bool IsOutSideBounds(int x, int y) const;
    BlockID GetTile(int x, int y) const;
    void SetTile(int x, int y, BlockID id);

    bool IsSolid(int x, int y) const;
    bool CollidesWith(Rectangle area) const;

    void LoadTextures();

private:

    BlockID world[WORLD_TOTAL_BLOCKS];     // i = y * WORLD_WIDTH + x

    Texture2D blockTextures[(int)BlockID::BLOCK_COUNT];

};