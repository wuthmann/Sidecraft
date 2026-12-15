#include "headers/GameScene.h"
#include "headers/SaveSystem.h"

#include <cmath>
#include <raylib.h>
#include <raymath.h>

//constants for gameplay
namespace {
    //interaction distance of 4 tiles
	const float MAX_TILE_INTERACTION_DISTANCE = TILE_SIZE * 4.0f;
	//line of sight step size, smaller = more accurate but slower
    //checks every quarter tile
	const float LINE_OF_SIGHT_STEP = TILE_SIZE / 4.0f;
}

// Start scene at 0 seconds
GameScene::GameScene(){

    elapsed = 0;

}

GameScene::~GameScene() = default;

bool GameScene::Initialize() {
    // Disable raylib's built-in exit key (ESC) so it can be used to open the menu
    SetExitKey(KEY_NULL);

    elapsed = 0.0f;
	controlsPopup.Initialize();
	controlsPopup.ClosePopup();

    world.GenerateWorld(GetRandomValue(0, 100)); //seed random for now
    
    world.LoadTextures();

	playerUI.LoadBlockTextures();

    Mob::LoadTextures();

    background.LoadTextures();

    camera.Initialize(Vector2(WORLD_WIDTH * TILE_SIZE / 2.0, SURFACE_BASE * TILE_SIZE)); //0,0 for now

    int spawnX = WORLD_WIDTH / 2;
    int spawnY = world.FindSurfaceY(spawnX);

	player.Initialize(Vector2(spawnX * TILE_SIZE, spawnY * TILE_SIZE - 64)); //spawn player 


	int x = spawnX + GetRandomValue(-20, 20);
	int y = world.FindSurfaceY(x);
	Vector2 spawnPos(x * TILE_SIZE, (y - 10) * TILE_SIZE);

	MiniBoss miniBoss;
	miniBoss.Initialize(MobID::MiniBoss, spawnPos);
	mobs.push_back(std::make_unique<MiniBoss>(miniBoss));


	//load save
	const bool loadedSave = SaveSystem::Load(world, player, playerHealth, mobs);

    return true;
}

void GameScene::Update(float dt) {

	if (controlsPopup.IsOpen()) {
		controlsPopup.Update(dt);
		return;
	}

    elapsed += dt;

	player.Update(dt, world);
	playerUI.Update();
	player.currentInventoryIndex = playerUI.GetSelectedSlot();

	if (player.justAttacked) {

		int damage = player.attackDamage;
		int heldItem = player.inv.ItemAtIndex(player.currentInventoryIndex);
		if (heldItem == 21) { //sword
			damage = 15;
		}

		for (const auto &mob : mobs) {
			if (CheckCollisionRecs(player.GetAttackRect(), mob->GetRect())) {
				mob->TakeDamage(damage);
			}
		}
	}

	//remove dead mobs	//go backwords so removing doesnt skip
	for (int i = mobs.size() - 1; i >= 0; i--) {
		if (mobs[i]->IsDead()) {
			mobs.erase(mobs.begin() + i);
		}
	}

    //update every mob for now
    for (int i = 0; i < mobs.size(); i++) {

		if (mobs[i]->IsDead() == false) {
			mobs[i]->UpdateTimers(dt);
			mobs[i]->Update(dt, world, player);
		}
        
    }

	//loop to check if a mob is damaging the player
	for (int i = 0; i < mobs.size(); i++) {

		int mobDamage = mobs[i]->GetDamage();

		if (mobDamage > 0 && mobs[i]->CanAttack()) {
			if (CheckCollisionRecs(player.GetRect(), mobs[i]->GetRect())) {

				playerHealth.TakeDamage(mobDamage);
				player.TakeHit();
				mobs[i]->StartAttackCooldown();

			}
		}

	}

	//player died go back to world spawn
	if (playerHealth.IsDead()) {

		playerHealth = Health(playerHealth.GetMaxHealth()); //heal

		//same spawn spot as the start of the game
		int spawnX = WORLD_WIDTH / 2;
		int spawnY = world.FindSurfaceY(spawnX);
		player.SetPosition(Vector2(spawnX * TILE_SIZE, spawnY * TILE_SIZE - 64));

	}

	//handle spawns
	UpdateSpawns();

    camera.Follow(player.GetCenter());
    camera.Update(dt);
    
}

void GameScene::Draw() {

    BeginDrawing();
    ClearBackground(SKYBLUE);

    background.Render(camera);

    camera.BeginMode();

    world.Render(camera);

    //draw every mob for now
    for (int i = 0; i < mobs.size(); i++) {
        mobs[i]->Render();
    }

    player.Render();

	Vector2 tilePos = player.GetMouseTilePosition(camera);
	int tileX = static_cast<int>(tilePos.x);
	int tileY = static_cast<int>(tilePos.y);
	playerUI.DrawTileHighlight(player, world, camera, tileX, tileY, CanInteractWithTile(tileX, tileY), HasAdjacentTile(tileX, tileY), TILE_SIZE);

    camera.EndMode();

    DrawFPS(10, 10);

	playerUI.DrawUI(); 

	if (controlsPopup.IsOpen()) {
		controlsPopup.DrawOverlay();
	}

    EndDrawing();
}

void GameScene::HandleInput(){
//back to menu with escape, save game state when exiting 
// TODO: change to pause menu
	if (IsKeyPressed(KEY_ESCAPE)) {
		SaveSystem::Save(world, player, playerHealth, mobs);
		RequestSceneChange(SCENE_NUMBER::StartMenu);
	}

	// Open controls pop-up with TAB
	if (IsKeyPressed(KEY_TAB)) {
		if (controlsPopup.IsOpen()) {
			controlsPopup.ClosePopup();
		}
		else {
			controlsPopup.OpenPopup(true);
		}
		return;
	}

	if (controlsPopup.IsOpen()) {
		controlsPopup.HandleInput();
		return;
	}

	//quicksave with f5
	if (IsKeyPressed(KEY_F5)) {
		SaveSystem::Save(world, player, playerHealth, mobs);
	}

	//quickload with f9
	if (IsKeyPressed(KEY_F9)) {
		SaveSystem::Load(world, player, playerHealth, mobs);
	}

    //left mouse button destroys tile
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        //get mouse position in tile space
        Vector2 mouseTilePosition = player.GetMouseTilePosition(camera);
        int tileX = static_cast<int>(mouseTilePosition.x);
        int tileY = static_cast<int>(mouseTilePosition.y);
        //check if inbounds
        if (world.IsOutSideBounds(tileX, tileY)) {
            return;
        }
        //destroy tile
		DestroyTile(tileX, tileY);
	}
	//right mouse button places tile, cannot be placed if currently destorying a tile
	else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
		//get mouse position in tile space
        Vector2 mouseTilePosition = player.GetMouseTilePosition(camera);
        int tileX = static_cast<int>(mouseTilePosition.x);
        int tileY = static_cast<int>(mouseTilePosition.y);
        //check if inbounds
        if (world.IsOutSideBounds(tileX, tileY)) {
            return;
        }
        //place tile
		PlaceTile(tileX, tileY);
	}

	//craft pickaxe with p
	if (IsKeyPressed(KEY_P)) {
		CraftPickaxe();
	}

	//craft sword with L
	if (IsKeyPressed(KEY_L)) {
		CraftSword();
	}

	//craft armour with M
	if (IsKeyPressed(KEY_M)) {
		CraftArmour();
	}
}

bool GameScene::DestroyTile(int x, int y){
	//check that player can interact with the tile
	if (!CanInteractWithTile(x, y)) {
		return false;
	}

	//get the block id,check if it can be broken
	BlockID id = world.GetTile(x, y);
	const BlockInfo& blockInfo = GetBlockInfo(id);
	if (!blockInfo.canBreak) {
		return false;
	}

	//check if player has pickaxe equipped if the block requires it
	int selectedItemId = player.inv.ItemAtIndex(player.currentInventoryIndex);

	if (blockInfo.requiresPickaxe && selectedItemId != 20) {
		return false;
	}

	//add item to inventory, if inventory is full or add fails, return false
	int inventoryIndex = player.inv.FindItemSlot(static_cast<int>(id));

	if (inventoryIndex == -1) {
		inventoryIndex = player.inv.FirstEmptySlot();
	}

	if (inventoryIndex == -1) {
		return false;
	}

	if (!player.inv.AddItem(static_cast<int>(id), 1, inventoryIndex)) {
		return false;
	}

	//set the destroyed tile to air
	world.SetTile(x, y, BlockID::Air);

	return true;
}

bool GameScene::PlaceTile(int x, int y){
	//check that player can interact with the tile
	if (!CanInteractWithTile(x, y)) {
		return false;
	}
	//check that the tile is air, if not return false
	if (world.GetTile(x, y) != BlockID::Air) {
		return false;
	}
	//check the tile is not in mid air
	if (!HasAdjacentTile(x, y)) {
		return false;
	}
	//setup a rectangle for the tile
	Rectangle tileRect = {
		static_cast<float>(x * TILE_SIZE),
		static_cast<float>(y * TILE_SIZE),
		static_cast<float>(TILE_SIZE),
		static_cast<float>(TILE_SIZE)
	};
	//check collision between tile rectangle and player
	//so player cannot place a tile inside themselves
	if (CheckCollisionRecs(tileRect, player.GetRect())) {
		return false;
	}

	//check collision against all mobs
	for (const auto& mobPtr : mobs) {
		if (CheckCollisionRecs(tileRect, mobPtr->GetRect())) {
			return false;
		}
	}

	//get the item id of the currently selected inventory slot, check if it is a valid block id
	int itemId = player.inv.ItemAtIndex(
		player.currentInventoryIndex
	);
	if (itemId < 1 || itemId >= static_cast<int>(BlockID::BLOCK_COUNT)) {
		return false;
	}
	BlockID blockId = static_cast<BlockID>(itemId);
	const BlockInfo& blockInfo = GetBlockInfo(blockId);

	//ore cant be placed as block, return false
	if (blockInfo.isOre) {
		return false;
	}

	//check that the player has at least 1 of the item in their inventory
	if (player.inv.QuantityAtIndex(player.currentInventoryIndex) <= 0) {
		return false;
	}

	//cheange the tile and remove from inventory
	world.SetTile(x, y, blockId);
	player.inv.RemoveItem(1, player.currentInventoryIndex);

	return true;
}

//check that the player can interact with the tile
bool GameScene::CanInteractWithTile(int tileX, int tileY) const{
    //check if itle is in bounds
	if (world.IsOutSideBounds(tileX, tileY)) {
		return false;
	}

    //find distance between player and tile
	Vector2 playerCenter = player.GetCenter();
	Vector2 tileCenter = {
		tileX * TILE_SIZE + TILE_SIZE / 2.0f,
		tileY * TILE_SIZE + TILE_SIZE / 2.0f
	};
	float distance = Vector2Distance(playerCenter, tileCenter);

    //check if tile is in range
	if (distance > MAX_TILE_INTERACTION_DISTANCE) {
		return false;
	}

	//check if there is line of sight to the tile
	return HasLineOfSight(tileX, tileY);
}

//check that there is no tiles between the player and the tile
bool GameScene::HasLineOfSight(int tileX, int tileY) const{
	//get the center of the player and tile, get distance and direction
	Vector2 start = player.GetCenter();
	Vector2 target = {
		tileX * TILE_SIZE + TILE_SIZE / 2.0f,
		tileY * TILE_SIZE + TILE_SIZE / 2.0f
	};
	Vector2 direction = Vector2Subtract(target, start);
	float distance = Vector2Length(direction);

    //avoid divide by zero, normalize direction
	if (distance == 0.0f) {
		return true;
	}
	direction = Vector2Scale(direction, 1.0f / distance);

	//step through the line from the player to the tile, checking for solid tiles
	for (float travelled = LINE_OF_SIGHT_STEP; travelled < distance; travelled += LINE_OF_SIGHT_STEP) {
		Vector2 position = Vector2Add(start,Vector2Scale(direction, travelled));
		int currentTileX = static_cast<int>(std::floor(position.x / TILE_SIZE));
		int currentTileY = static_cast<int>(std::floor(position.y / TILE_SIZE));

		//check if tile is the target tile, if so return true
		if (currentTileX == tileX && currentTileY == tileY) {
			return true;
		}

		//check if tile is solid, if so return false
		if (world.IsSolid(currentTileX, currentTileY)) {
			return false;
		}
	}
	return true;
}

//check for solid tiles in all 4 directions
bool GameScene::HasAdjacentTile(int tileX, int tileY) const{
	//setup directions (constexpr is a compile time const)
	constexpr int directions[4][2] = {
		{ 0, -1 }, // Above
		{ 0,  1 }, // Below
		{ -1, 0 }, // Left
		{ 1,  0 }  // Right
	};
	//check each direction for a solid tile
	for (const auto& direction : directions) {
		int adjacentX = tileX + direction[0];
		int adjacentY = tileY + direction[1];

		if (!world.IsOutSideBounds(adjacentX, adjacentY) &&
			world.IsSolid(adjacentX, adjacentY)) {
			return true;
		}
		//wood does not have collision, so check for wood as well
		if (!world.IsOutSideBounds(adjacentX, adjacentY) &&
			world.GetTile(adjacentX, adjacentY) == BlockID::Wood) {
			return true;
		}
	}

	return false;
}

bool GameScene::CraftPickaxe() {
	//check if player has enough wood (3) in inventory
	int woodSlot = player.inv.FindItemSlot(static_cast<int>(BlockID::Wood));
	if (woodSlot == -1 || player.inv.QuantityAtIndex(woodSlot) < 3) {
		return false;
	}
	//check if player already has a pickaxe in inventory
	int pickaxeSlot = player.inv.FindItemSlot(20);
	if (pickaxeSlot != -1) {
		return false;
	}
	//check if inventory has space for pickaxe, if not return false
	pickaxeSlot = player.inv.FirstEmptySlot();
	if (pickaxeSlot == -1) {
		return false;
	}
	//remove 3 wood from inventory
	if (!player.inv.RemoveItem(3, woodSlot)) {
		return false;
	}
	//add pickaxe to inventory
	player.inv.AddItem(20, 1, pickaxeSlot);
	return true;
}

bool GameScene::CraftSword() {
	//check if player already has a sword in inventory
	int swordSlot = player.inv.FindItemSlot(21);
	if (swordSlot != -1) {
		return false;
	}
	//check if player has enough wood (1) and iron (2) in inventory
	int woodSlot = player.inv.FindItemSlot(static_cast<int>(BlockID::Wood));
	if (woodSlot == -1 || player.inv.QuantityAtIndex(woodSlot) < 1) {
		return false;
	}
	int ironSlot = player.inv.FindItemSlot(static_cast<int>(BlockID::Iron));
	if (ironSlot == -1 || player.inv.QuantityAtIndex(ironSlot) < 2) {
		return false;
	}
	//check if inventory has space for sword, if not return false
	swordSlot = player.inv.FirstEmptySlot();
	if (swordSlot == -1) {
		return false;
	}
	//remove 1 wood and 2 iron from inventory
	if (!player.inv.RemoveItem(1, woodSlot)) {
		return false;
	}
	if (!player.inv.RemoveItem(2, ironSlot)) {
		return false;
	}
	//add sword to inventory
	player.inv.AddItem(21, 1, swordSlot);
	return true;
}

bool GameScene::CraftArmour() {
	//check if player currently has armour
	if (player.hasArmour) {
		return false;
	}
	//check player has enough iron (5) in inventory
	int ironSlot = player.inv.FindItemSlot(static_cast<int>(BlockID::Iron));
	if (ironSlot == -1 || player.inv.QuantityAtIndex(ironSlot) < 5) {
		return false;
	}
	//remove iron from inventory
	if (!player.inv.RemoveItem(5, ironSlot)) {
		return false;
	}
	//give player armour
	player.hasArmour = true;
	return true;
}

void GameScene::SpawnMob(MobID type)
{
	if (type == MobID::Chicken || type == MobID::Bunny) { //hardcode the selection for now

		//SPAWN THE MOB ON THE SURFACE
		int x = GetRandomValue(0, WORLD_WIDTH - 1);
		int y = world.FindSurfaceY(x);

		Mob mob;
		mob.Initialize(type, Vector2(x * TILE_SIZE, (y - 1) * TILE_SIZE));
		mobs.push_back(std::make_unique<Mob>(mob));

	}
	else if (type == MobID::Zombie) {

		//SPAWN THE MOB IN A CAVE
		int x = GetRandomValue(0, WORLD_WIDTH - 1);
		int y = GetRandomValue(world.FindSurfaceY(x) + 15, WORLD_HEIGHT - 2); //somewhere underground
		//top left 0,0
		//find surface y, go 15 deeper, and somewhere between that and our max world height

		//needs air blocks to stand in and solid ground under
		if (world.GetTile(x, y) == BlockID::Air && world.GetTile(x + 1, y) == BlockID::Air &&
			world.GetTile(x, y - 1) == BlockID::Air && world.GetTile(x + 1, y - 1) == BlockID::Air &&
			world.GetTile(x, y - 2) == BlockID::Air && world.GetTile(x + 1, y - 2) == BlockID::Air) {
			//just check the whole damn zombie
			Zombie zombie;
			zombie.Initialize(MobID::Zombie, Vector2(x * TILE_SIZE, (y + 1) * TILE_SIZE - 1));
			mobs.push_back(std::make_unique<Zombie>(zombie));
		}
	}
	else if (type == MobID::Slime) {
		//SPAWN THE MOB ON THE SURFACE
		int x = GetRandomValue(0, WORLD_WIDTH - 1);
		int y = world.FindSurfaceY(x) - 10;

		//needs air blocks to stand in and solid ground under
		Slime slime;
		slime.Initialize(MobID::Slime, Vector2(x * TILE_SIZE, (y + 1) * TILE_SIZE - 1));
		mobs.push_back(std::make_unique<Slime>(slime));

	}

}

void GameScene::UpdateSpawns()
{

	int chickens = 0;
	int bunnies = 0;
	int zombies = 0;
	int slimes = 0;

	for (int i = 0; i < mobs.size(); i++) {
		if (mobs[i]->GetType() == MobID::Chicken) {
			chickens++;
		}
		if (mobs[i]->GetType() == MobID::Bunny) {
			bunnies++;
		}
		if (mobs[i]->GetType() == MobID::Zombie) {
			zombies++;
		}
		if (mobs[i]->GetType() == MobID::Slime) {
			slimes++;
		}
	}

	if (chickens < 20) {
		SpawnMob(MobID::Chicken);
	}
	if (bunnies < 20) {
		SpawnMob(MobID::Bunny);
	}
	if (zombies < 20) {
		SpawnMob(MobID::Zombie);
	}
	if (slimes < 20) {
		SpawnMob(MobID::Slime);
	}

}
