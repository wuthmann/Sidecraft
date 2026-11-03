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

class World {

public:

    World();

    void GenerateWorld(int seed);
    void Render(GameCamera& camera) const;

    bool IsOutSideBounds(int x, int y) const;
    BlockID GetTile(int x, int y) const;
    void SetTile(int x, int y, BlockID id);

private:

    BlockID world[WORLD_TOTAL_BLOCKS];     // i = y * WORLD_WIDTH + x

};