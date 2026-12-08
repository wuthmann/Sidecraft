#include "headers/Health.h"


Health::Health(int maxHealth) {
	m_maxHealth = std::max(1, maxHealth);
	m_currentHealth = m_maxHealth;
}

void Health::TakeDamage(int amount) {
	if (IsDead() || amount <= 0) return;
	// checks if current health is less than or equal to 0, if so, sets current health to 0
	m_currentHealth -= amount;
	if (m_currentHealth < 0) {
		m_currentHealth = 0;
	}
}

void Health::Heal(int amount)
{
	if (IsDead() || amount <= 0.0f) return;
	// checks if current health is greater than max health, if so, sets current health to max health
	// as well as checks if current health is less than or equal to 0 when they try to heal, if so, sets current health to 0
	m_currentHealth += amount;
	if (m_currentHealth > m_maxHealth) {
		m_currentHealth = m_maxHealth;
	}
}

//used for loading player health
void Health::SetHealth(int amount) {
	if (amount < 0) {
		m_currentHealth = 0;
	}
	else if (amount > m_maxHealth) {
		m_currentHealth = m_maxHealth;
	}
	else {
		m_currentHealth = amount;
	}
}

bool Health::IsDead() const
{
	return m_currentHealth <= 0;
}

int Health::GetCurrentHealth() const
{
	// returns the current health of the player used for UI and other things
	return m_currentHealth;
}

int Health::GetMaxHealth() const
{
	return m_maxHealth;
}



