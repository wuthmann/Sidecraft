#pragma once
#include <vector>
#include "Scene.h"
#include "GameCamera.h"
#include "World.h"
#include "Background.h"
#include "Player.h"
#include "headers/PlayerUI.h"
#include "headers/Health.h"
#include "Mob.h"
#include "headers/Zombie.h"
#include "headers/MiniBoss.h"
#include "headers/Slime.h"
#include "headers/ControlsScene.h"

class GameScene : public Scene {
public:
    GameScene();
    ~GameScene() override;

    bool Initialize() override;
    void Update(float dt) override;
    void Draw() override;
    void HandleInput() override;
    //gameplay functions
	bool DestroyTile(int x, int y);
	bool PlaceTile(int x, int y);

private:
	bool CanInteractWithTile(int tileX, int tileY) const;
	bool HasLineOfSight(int tileX, int tileY) const;
	bool HasAdjacentTile(int tileX, int tileY) const;
    bool CraftPickaxe();
	bool CraftSword();
    bool CraftArmour();
    void SpawnMob(MobID type);
    void UpdateSpawns();

    float elapsed;
    GameCamera camera;
    World world;
    Background background;
    Player player;
    std::vector<std::unique_ptr<Mob>> mobs;

	Inventory playerInventory;
	Health playerHealth;
    ControlsScene controlsPopup;

	bool isPaused = false;
	PlayerUI playerUI{ &playerHealth, &player.inv, 9 };
};