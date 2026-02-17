#pragma once

#include "Thistle2D/CircleTrigger.h"

namespace tg
{
	class PotionObject final : public th::CircleTrigger
	{
	public:
		PotionObject(const th::TTextureID& texture);
		IMPLEMENT_CLONE(PotionObject);

		void Init() override;
		void OnActivated() override;
		void Exit() override;
		void Update(float dt) override;

		void OnCollisionStart(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape) override;

		int32 GetHealingAmount() const { return m_HealingAmount; }
		void SetHealingAmount(int32 healing) { m_HealingAmount = healing; }

	private:
		int32 m_HealingAmount = 1;

		vec2 m_BasePosition;
		vec2 m_LocalOffset;
		float m_AngleAccum = 0.f;
	};
}