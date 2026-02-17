#pragma once

#include "AnimController.h"
#include "GameDefines.h"
#include "Health.h"
#include "Stats.h"

#include "Thistle2D/PhysicalObject.h"

namespace th
{
	class GlobalBlackboard;
}

namespace tg
{
	struct PlayerStats;

	class PlayerController final : public th::PhysicalObject
	{
	public:
		PlayerController(const th::TTextureID& texture);
		IMPLEMENT_CLONE(PlayerController);

		void Init() override;
		void Exit() override;
		void OnActivated() override;
		void OnDeactivated() override;
		void Update(float dt) override;

		void OnCollisionStart(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape) override;
		void OnCollisionEnded(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape) override;

		void DoDamage(int32 damage);
		void DoHealing(int32 healing);

	private:
		void UpdateBlackboard(th::GlobalBlackboard& blackboard);
		void UpdateColor(float dt);

		enum class EPlayerState
		{
			Idle,
			Walking,
			Dashing,
		};
		EPlayerState m_State = EPlayerState::Idle;
		vec2 GetCurrentVelocityDirection() const;
		bool CanFire() const { return m_State != EPlayerState::Dashing; }

		struct DashState
		{
			vec2 m_Direction;
			int32 m_NumDashes = 0;
			float m_DashRechargeTimer = 0.f;
			float m_Timer = 0.f;
			float m_CooldownTimer = 0.f;
			float m_Speed = 0.f;
		};
		DashState m_DashState;

		float SetupNewDash(const vec2& dir, const PlayerStats& stats);

		AnimController m_AnimController;
		Health m_Health;

		// color tracking
		bool m_WasHealed = false;
		bool m_WasDamaged = false;
		bool m_Collected = false;
		th::vec4 m_RegularColor;
		float m_DamagedTimer = 0.f;
		float m_HealedTimer = 0.f;
		float m_CollectedTimer = 0.f;
		int32 m_CoinsCollected = 0;
	};
}