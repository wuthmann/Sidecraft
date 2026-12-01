#include "headers/GameScene.h"

#include <cmath>
#include <raylib.h>

// Start scene at 0 seconds
GameScene::GameScene(){

    elapsed = 0;

}

GameScene::~GameScene() = default;

bool GameScene::Initialize() {
    // Disable raylib's built-in exit key (ESC) so it can be used to open the menu
    SetExitKey(KEY_NULL);

    elapsed = 0.0f;

    world.GenerateWorld(GetRandomValue(0, 100)); //seed random for now
    
    world.LoadTextures();

    Mob::LoadTextures();

    background.LoadTextures();

    camera.Initialize(Vector2(WORLD_WIDTH * TILE_SIZE / 2.0, SURFACE_BASE * TILE_SIZE)); //0,0 for now

    int spawnX = WORLD_WIDTH / 2;
    int spawnY = world.FindSurfaceY(spawnX);

	player.Initialize(Vector2(spawnX * TILE_SIZE, spawnY * TILE_SIZE - 64)); //spawn player 

    for (int i = 0; i < 5; i++) {

        int x = spawnX + GetRandomValue(-20, 20);
        int y = world.FindSurfaceY(x);

        Vector2 spawnPos(x * TILE_SIZE, (y - 10) * TILE_SIZE);

        Mob chicken;
        chicken.Initialize(MobID::Chicken, spawnPos);
        mobs.push_back(std::make_unique<Mob>(chicken));

		Zombie zombie;
		zombie.Initialize(MobID::Zombie, spawnPos);
        mobs.push_back(std::make_unique<Zombie>(zombie));

    }

    return true;
}

void GameScene::Update(float dt) {

    elapsed += dt;

    player.Update(dt, world);  

    //update every mob for now 
    //lowk used lil bit of AI :(
   /* for (int i = 0; i < mobs.size(); i++) {
        if (mobs[i].GetType() == MobID::Zombie) {
            ((Zombie&)mobs[i]).Update(dt, world, player);
        }
        else {
            mobs[i].Update(dt, world);
        }
    }*/
    for (const auto &m : mobs) {
        m->Update(dt, world, player);
    }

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

    camera.EndMode();

    DrawFPS(10, 10);

	playerUI.DrawUI(); 

    EndDrawing();
}

void GameScene::HandleInput() {
    // Switch to start menu on ESC
    if (IsKeyPressed(KEY_ESCAPE)) {
        RequestSceneChange(SCENE_NUMBER::StartMenu);
    }
}

bool GameScene::DestroyTile(int x, int y) {
    //get the block id
	BlockID id = world.GetTile(x, y);
	//check if block can break
    if (GetBlockInfo(id).canBreak == false) {
        return false;
    }
	//check if block requires pickaxe and if player does not have one equipped
    if (GetBlockInfo(id).requiresPickaxe && player.inv.ItemAtIndex(player.CurrentInventoryIndex) != 20) {
        return false;
	}
    //check if in inventory
	int index = player.inv.FindItemSlot((int)id);
    //if not found, find first empty slot
    if (index == -1) { 
        index = player.inv.FirstEmptySlot();
	}
	//if inventory is not full add to inventory
    if (index != -1) {
        player.inv.AddItem((int)id, 1, index);
	}
	//change tile to air, return true
    world.SetTile(x, y, BlockID::Air);
    return true;
}

bool GameScene::PlaceTile(int x, int y) {
    //check that the tile is air, if not return false
    if (world.GetTile(x, y) != BlockID::Air) {
        return false;
    }
	int itemId = player.inv.ItemAtIndex(player.CurrentInventoryIndex);
	//check if curently selected item is a block, if not return false
    if (itemId < 1 || itemId >= (int)BlockID::BLOCK_COUNT) {
        return false;
	}
    //check if block is placable (isnt ore)
    if (!GetBlockInfo((BlockID)itemId).isOre) {
        return false;
	}
	//set the world title, remove from inventory, return true
	world.SetTile(x, y, (BlockID)itemId);
	player.inv.RemoveItem(1, player.CurrentInventoryIndex);
    return true;
}