#pragma once

#include "Thistle2D/CircleTrigger.h"

namespace tg
{
	class CoinObject final : public th::CircleTrigger
	{
	public:
		CoinObject(const th::TTextureID& texture);
		IMPLEMENT_CLONE(CoinObject);

		void Init() override;
		void OnActivated() override;
		void Exit() override;
		void Update(float dt) override;

		void OnCollisionStart(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape) override;

	private:
		vec2 m_BasePosition;
		vec2 m_LocalOffset;
		float m_AngleAccum = 0.f;
	};
}