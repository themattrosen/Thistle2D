#pragma once

#include "Thistle2D/RenderableObject.h"

namespace tg
{
	struct PlayerStats;

	class WandController final : public th::RenderableObject
	{
	public:
		WandController(const th::TTextureID& texture, const std::string& projectileArchetype);
		IMPLEMENT_CLONE(WandController);

		void Init() override;
		void Exit() override;
		void Update(float dt) override;

	private:
		void UpdateBlackboard();
		void HandleFire(const tg::PlayerStats& stats);
		bool CanPlayerFire() const;

		std::string m_ProjectileArchetype;
		vec2 m_TargetDirection;
		float m_FireTimer = 0.f;
	};
}