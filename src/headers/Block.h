#pragma once
#include <raylib.h>


enum class BlockID : int {

	Air = 0,
	Grass = 1,

	BLOCK_COUNT //will always be equal to the total number of blocks we have

};


struct BlockInfo {

	const char* name;
	Color colour;		//canada rise!
	bool requiresPickaxe;
	bool collisionEnabled;
	bool canBreak;		//cant break air? might remove

};

BlockInfo BLOCKS[] = {
	//NAME       COLOUR     REQPICK     COLLISION     CANBREAK
	{  "Air",    BLANK,     false,      false       , false}, //id == (0 = Air)
	{  "Grass",  GREEN,     false,      true        , true},

};

BlockInfo GetBlockInfo(BlockID _id) {
	int id = (int)_id;
	return BLOCKS[id];
}