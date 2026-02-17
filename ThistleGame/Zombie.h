#pragma once

#include "EnemyObject.h"

namespace tg
{
	class Zombie : public EnemyObject
	{
	public:
		Zombie(const std::string& name, const th::TTextureID& texture, int32 coinsOnDeath);
		IMPLEMENT_CLONE(Zombie);

		void Init() override;
		void Exit() override;
		void Update(float dt) override;

		void OnCollideWithPlayer(th::GameObject* player) override;
		void OnCollideWithProjectile(th::GameObject* projectile) override;

		float GetMoveSpeed() const { return m_MoveSpeed; }
		void SetMoveSpeed(float moveSpeed) { m_MoveSpeed = moveSpeed; }

		float GetDetectionRange() const { return m_DetectionRange; }
		void SetDetectionRange(float detectionRange) { m_DetectionRange = detectionRange; }

		int32 GetMaxHealth() const { return m_Health.GetMaxHealth(); }
		void SetMaxHealth(int32 health) { m_Health.SetMaxHealth(health); }
		int32 GetCurrentHealth() const { return m_Health.GetCurrentHealth(); }
		void SetCurrentHealth(int32 health) { m_Health.SetCurrentHealth(health); }

	private:
		enum class EState
		{
			Spawning,
			Following,
			Reeling,
			Dying,
		};

		void HandleDamage(int32 damage);

		EState m_State = EState::Spawning;
		float m_ReelingTimer = 0.f;
		float m_SpawnTimer = 0.f;
		th::vec4 m_RegularColor;
		vec2 m_ReelDirection;
		float m_ReelSpeed = 0.f;
		float m_DyingTimer = 0.f;

		float m_MoveSpeed;
		float m_DetectionRange;
		int32 m_CoinsOnDeath;

		th::vec4 GetAlpha() const;
		void SpawnCoins();
	};
}