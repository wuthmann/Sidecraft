#include "headers/World.h"

World::World()
{

	for (int i = 0; i < WORLD_TOTAL_BLOCKS; i++) {
		world[i] = BlockID::Air;
	}

}
