#pragma once

#include "Block.h"

const int WORLD_WIDTH = 1024; 
const int WORLD_HEIGHT = 256; 
const int TILE_SIZE = 16;
const int WORLD_TOTAL_BLOCKS = WORLD_WIDTH * WORLD_HEIGHT;

class World {

public:

    World();

    //BlockID GetTile(int x, int y) const;
    //void SetTile(int x, int y, BlockID id);

    //void GenerateWorld();
    //void DrawWorld();

private:

    BlockID world[WORLD_TOTAL_BLOCKS];     // i = y * WORLD_WIDTH + x

};