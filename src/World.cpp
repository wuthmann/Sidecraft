#include "headers/World.h"

World::World()
{

	for (int i = 0; i < WORLD_TOTAL_BLOCKS; i++) {
		world[i] = BlockID::Air;
	}

}

//theoretical setup for block destruction
//getTile(x,y) -> BlockID
//add to inventory
//setTile(x,y,BlockID::Air)

//theoretical setup for block placement
//if (getTile(x,y) == BlockID::Air) && currently selected item == block{
//setTile(x,y,currently selected item)
//remove from inventory