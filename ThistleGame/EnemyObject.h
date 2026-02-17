#pragma once

#include "AnimController.h"
#include "Health.h"
#include "Thistle2D/PhysicalObject.h"

namespace tg
{
	class EnemyObject : public th::PhysicalObject
	{
	public:
		EnemyObject(
			const std::string& name, 
			const th::TTextureID& texture, 
			float mass, 
			int32 maxHealth,
			float animOffsetNeg,
			float animOffsetPos,
			float animCurrRotation);

		void OnCollisionStart(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape) override;

		virtual void OnCollideWithPlayer(th::GameObject* player) = 0;
		virtual void OnCollideWithProjectile(th::GameObject* projectile) = 0;

		void SetDamage(int32 damage) { m_Damage = damage; }
		int32 GetDamage() const { return m_Damage; }

	protected:
		Health m_Health;
		AnimController m_AnimController;
		int32 m_Damage = 1;
	};
}