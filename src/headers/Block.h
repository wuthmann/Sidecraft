#pragma once
#include <raylib.h>


enum class BlockID : int {

	Air = 0,
	Dirt,		// 1
	Stone,		// 2
	Coal,		// 3
	Iron,		// 4
	Diamond,	// 5
	Wood,		// 6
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

inline const BlockInfo BLOCKS[] = {
	//NAME       COLOUR     REQPICK     COLLISION     CANBREAK     OREONBREAK
	{  "Air",    BLANK,     false,      false       , false,      false}, //id == (0 = Air)
	{  "Dirt",   GREEN,     false,      true        , true,       false}, //id == (1 = Dirt)
	{  "Stone",  GRAY,      true,       true        , true,       false}, //id == (2 = Stone)
	{  "Coal",   BLACK,     true,       true        , true,       true},  //id == (3 = Coal)
	{  "Iron",   LIGHTGRAY, true,       true        , true,       true},  //id == (4 = Iron)
	{  "Diamond",BLUE,      true,       true        , true,       true},  //id == (5 = Diamond)
	{  "Wood",   BROWN,     false,      true        , true,       false}, //id == (6 = Wood)
};

inline const BlockInfo& GetBlockInfo(BlockID id) {

	return BLOCKS[(int)id];

}