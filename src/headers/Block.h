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
	bool oreOnBreak;	//if true, will drop an ore when broken, will drop block if false

};

BlockInfo BLOCKS[] = {
	//NAME       COLOUR     REQPICK     COLLISION     CANBREAK     OREONBREAK
	{  "Air",    BLANK,     false,      false       , false,      false}, //id == (0 = Air)
	{  "Dirt",   GREEN,     false,      true        , true,       false}, //id == (1 = Dirt)
	{  "Stone",  GRAY,      true,       true        , true,       false}, //id == (2 = Stone)
	{  "Coal",   BLACK,     true,       true        , true,       true}, //id == (4 = Coal)
	{  "Iron",   LIGHTGRAY, true,       true        , true,       true}, //id == (5 = Iron)
	{  "Diamond",BLUE,      true,       true        , true,       true}, //id == (6 = Diamond)
	{  "Wood",   BROWN,     false,      true        , true,       false}, //id == (7 = Wood)
};

BlockInfo GetBlockInfo(BlockID _id) {
	int id = (int)_id;
	return BLOCKS[id];
}