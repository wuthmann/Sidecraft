#pragma once
#include <iostream>

class Health
{
public:
	Health(int maxHealth = 100);
	void TakeDamage(int amount);
	void Heal(int amount);
	void SetHealth(int amount);

	bool IsDead() const;
	int GetCurrentHealth() const;
	int GetMaxHealth() const;

private:
	int m_maxHealth;
	int m_currentHealth;
};

