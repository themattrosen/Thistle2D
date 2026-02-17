#pragma once

#include "Thistle2D/Definitions.h"

namespace tg
{
	class Health
	{
	public:
		Health(int32 maxHealth)
			: m_MaxHealth(maxHealth)
			, m_CurrentHealth(maxHealth)
		{}

		void DoDamage(int32 damage)
		{
			m_CurrentHealth -= damage;
		}

		bool IsDead() const { return m_CurrentHealth <= 0; }

		void DoHealing(int32 healing)
		{
			m_CurrentHealth = CLAMP(0, m_MaxHealth, m_CurrentHealth + healing);
		}

		void Reset()
		{
			m_CurrentHealth = m_MaxHealth;
		}

		int32 GetMaxHealth() const { return m_MaxHealth; }
		void SetMaxHealth(int32 maxHealth) { m_MaxHealth = maxHealth; }
		int32 GetCurrentHealth() const { return m_CurrentHealth; }
		void SetCurrentHealth(int32 health) 
		{
			m_CurrentHealth = CLAMP(0, m_MaxHealth, health);
		}

	private:
		int32 m_MaxHealth;
		int32 m_CurrentHealth;
	};
}