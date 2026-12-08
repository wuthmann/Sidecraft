#pragma once
#include <raylib.h>

#include "World.h"
#include "Health.h"
#include "Player.h"

//very similar to our Block.h class

enum class MobID : int {

	Chicken = 0,
	Bunny,		// 2
	Slime,		// 3
	Zombie,		// 4
	MiniBoss,	// 5
	MOB_COUNT	//will always be equal to the total number of blocks we have

};


struct MobInfo {

	const char* name;
	const char* texturePath;

	float frameW; //size of ONE frame in the sprite sheet
	float frameH;

	float width; //hitbox size (smaller than the frame)
	float height;

	int walkFrameStart; //first walking frame
	int walkFrameEnd;  //last walking frame

	float speed;
	int maxHealth;

	int damage; //0 = harmless

};

inline const MobInfo Mobs[] = {
	// NAME        TEXTURE                        FRAME W/H     HITBOX W/H    WALK START/END    SPEED MHEALH DAMAGE
	{  "Chicken", "assets/Mob/Mob_Chicken.png",    52,  40,     20,  28,     1,  8,           60.0f,   20,  0}, 
	{  "Bunny",   "assets/Mob/Mob_Bunny.png",      48,  40,     20,  26,     1,  6,           120.0f,   10,  0},
	{  "Slime",   "assets/Mob/Mob_Slime.png",      74,  52,     32,  36,     0,  3,           50.0f,   40,  5}, 
	{  "Zombie",  "assets/Mob/Mob_Zombie.png",     38,  48,     20,  44,     0,  2,           40.0f,   50,  10}, 
    { "MiniBoss",  "assets/Mob/Mob_MiniBoss.png",  38,  48,     20,  44,     0,  2,           60.0f,   100, 20},
};
//assets/Mob/Mob_Zombie.png
// 
// 
//ITEM IDs not stored in Block.h
//-1 is nothing
//20 is pickaxe

class Mob {

protected:

	Color colour = WHITE; //slimetest

	Health health; //for later when we have damage
	float normalSpeed;
	float speed;
	int damage = 0;

	MobID type = MobID::Chicken; //default
	Rectangle rect = { 0, 0, 0, 0 }; //empty hitbox settings
	Vector2 vel = { 0, 0 };

	bool facingRight = true; //which way walking
	float turnTimer = 0.0f;

	float gravity = 2000.0f; //? TODO maybe a global var

	float hitTimer = 0.0f; 
	float attackCooldown = 0.0f;

	//anim
	int frameIndex = 0;
	float animTimer = 0.0f;
	int walkFrameStart = 0;	//first walking frame
	int walkFrameEnd = 0;	//last walking frame
	float frameW = 0.0f;
	float frameH = 0.0f;

	//one texture per Mob
	inline static Texture2D textures[(int)MobID::MOB_COUNT] = {};

public:

	static void LoadTextures(); //call once, like world.LoadTextures()
	MobID GetType() const;
	void Initialize(MobID id, Vector2 spawnPoint);
	virtual void Update(float dt, const World& world, const Player& player);
	void Render() const;

	Rectangle GetRect() const;
	Vector2 GetPosition() const;
	void SetPosition(Vector2 position);

	int GetHealth() const;
	void SetHealth(int currentHealth);

	//attack
	int GetDamage();
	void TakeDamage(int amount);
	bool IsDead();

	void UpdateTimers(float dt);
	bool CanAttack();
	void StartAttackCooldown();


};