#include "headers/Health.h"


Health::Health(int maxHealth) {
	m_maxHealth = std::max(1, maxHealth);
	m_currentHealth = m_maxHealth;
}

void Health::TakeDamage(int amount) {
	if (IsDead() || amount <= 0) return;

	m_currentHealth -= amount;
	if (m_currentHealth < 0) {
		m_currentHealth = 0;
	}
}

void Health::Heal(int amount)
{
	if (IsDead() || amount <= 0.0f) return;

	m_currentHealth += amount;
	if (m_currentHealth > m_maxHealth) {
		m_currentHealth = m_maxHealth;
	}
}

bool Health::IsDead() const
{
	return m_currentHealth <= 0;
}

int Health::GetCurrentHealth() const
{
	return m_currentHealth;
}

int Health::GetMaxHealth() const
{
	return m_maxHealth;
}



