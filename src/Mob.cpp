#include "headers/Mob.h"
#include  "headers/Player.h"

void Mob::LoadTextures()
{
	//ONCE load textures for every mob
	for (int i = 0; i < (int)MobID::MOB_COUNT; i++) {
		textures[i] = LoadTexture(Mobs[i].texturePath);
	}
}

void Mob::Initialize(MobID id, Vector2 spawnPoint) {

	type = id;

	const MobInfo& info = Mobs[(int)type];

	rect.x = spawnPoint.x;
	rect.y = spawnPoint.y - info.height;
	rect.width = info.width;
	rect.height = info.height;

	health = Health(info.maxHealth);
	speed = info.speed;

	walkFrameStart = info.walkFrameStart;
	walkFrameEnd = info.walkFrameEnd;

	frameIndex = walkFrameStart;
	frameW = info.frameW;
	frameH = info.frameH;

	facingRight = GetRandomValue(0, 1);
	turnTimer = GetRandomValue(10, 30) / 10.0f; //walk 1 - 3 secs before turn

}

 void Mob::Update(float dt, const World& world, const Player& player) {

	//our... "ai"
	//walk then turn then walk then turn
	turnTimer -= dt;
	if (turnTimer <= 0) {
		facingRight = !facingRight;
		turnTimer = GetRandomValue(10, 30) / 10.0f;
	}

	if (facingRight) {
		vel.x = speed;
	}
	else {
		vel.x = -speed;
	}

	//grav
	vel.y += gravity * dt;

	//collision x and turn around if we hit a wall
	rect.x += vel.x * dt;
	if (world.CollidesWith(rect)) {
		rect.x -= vel.x * dt;
		facingRight = !facingRight;
	}

	//collision y
	rect.y += vel.y * dt;
	if (world.CollidesWith(rect)) {
		rect.y -= vel.y * dt;
		vel.y = 0;
	}

	//walking frames
	animTimer += dt;

	if (animTimer > 0.25f) {

		frameIndex++;

		if (frameIndex > walkFrameEnd) {

			frameIndex = walkFrameStart;

		}

		animTimer = 0.0f;

	}

}

void Mob::Render() const {

	Rectangle frameRect;

	frameRect.x = 0;
	frameRect.y = frameIndex * frameH;
	frameRect.width = frameW;
	frameRect.height = frameH;

	//flip flip
	if (facingRight) {

		frameRect.width = -frameRect.width;

	}

	Vector2 drawPos( (rect.x + rect.width / 2 - frameW / 2), (rect.y + rect.height - frameH + 2)); // + 2 looks good

	DrawTextureRec(textures[(int)type], frameRect, drawPos, WHITE);

}



Rectangle Mob::GetRect() const {

	return rect;

}

void Mob::TakeDamage(int amount)
{
	health.TakeDamage(amount);
}

bool Mob::IsDead() {

	return health.IsDead();

}