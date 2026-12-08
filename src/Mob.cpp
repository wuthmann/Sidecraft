#include "headers/Mob.h"
#include  "headers/Player.h"

void Mob::LoadTextures()
{
	//ONCE load textures for every mob
	for (int i = 0; i < (int)MobID::MOB_COUNT; i++) {
		textures[i] = LoadTexture(Mobs[i].texturePath);
	}
}

MobID Mob::GetType() const
{
	return type;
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
	normalSpeed = info.speed;
	damage = info.damage;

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
		turnTimer = GetRandomValue(10, 60) / 10.0f;
	}

	if (facingRight) {
		vel.x = speed;
	}
	else {
		vel.x = -speed;
	}

	//grav
	vel.y += gravity * dt;

	//collision x and turn around if we hit a 2 BLOCK HIGH wall
	rect.x += vel.x * dt;
	if (world.CollidesWith(rect)) {
		rect.x -= vel.x * dt;

		Rectangle stepUp = rect;

		stepUp.x += vel.x * dt;
		stepUp.y -= TILE_SIZE + 2;

		if (world.CollidesWith(stepUp) == false) {
			rect = stepUp;
		} else {
			facingRight = !facingRight;
		}
	}

	//collision y
	rect.y += vel.y * dt;
	if (world.CollidesWith(rect)) {
		rect.y -= vel.y * dt;
		vel.y = 0;
	}

	//walking frames
	animTimer += dt;

	if (animTimer > 0.1f) {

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

	//flash red when hit
	Color tint = colour;
	if (hitTimer > 0) {
		tint = RED;
	}

	DrawTextureRec(textures[(int)type], frameRect, drawPos, tint);

}



Rectangle Mob::GetRect() const {

	return rect;

}

int Mob::GetDamage()
{
	return damage;
}

void Mob::TakeDamage(int amount)
{
	health.TakeDamage(amount);
	hitTimer = 0.2f;
}

bool Mob::IsDead() {

	return health.IsDead();

}

void Mob::UpdateTimers(float dt)
{
	//red flash
	if (hitTimer > 0) {
		hitTimer -= dt;
	}

	if (attackCooldown > 0) {
		attackCooldown -= dt;
	}

	//slow em down a bit
	if (hitTimer > 0) {
		speed = normalSpeed / 2;
	}
	else {
		speed = normalSpeed;
	}

}

bool Mob::CanAttack()
{
	return attackCooldown <= 0;
}

void Mob::StartAttackCooldown()
{
	attackCooldown = 0.75f;
}

Vector2 Mob::GetPosition() const {
	return { rect.x, rect.y };
}

void Mob::SetPosition(Vector2 position) {
	rect.x = position.x;
	rect.y = position.y;
}

int Mob::GetHealth() const {
	return health.GetCurrentHealth();
}

void Mob::SetHealth(int currentHealth) {
	health.SetHealth(currentHealth);
}
