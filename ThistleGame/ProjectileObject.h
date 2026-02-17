#pragma once

#include "Thistle2D/PhysicalObject.h"

namespace tg
{
	class ProjectileObject final : public th::PhysicalObject
	{
	public:
		ProjectileObject(const th::TTextureID& texture, const std::string& projectileArchetype);
		IMPLEMENT_CLONE(ProjectileObject);

		void OnActivated() override;
		void OnDeactivated() override;
		void OnCollisionStart(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape) override;
		void Update(float dt) override;

		int32 GetDamageAmount() const { return m_Damage; }
		int32 GetNumForks() const { return m_NumForks; }
		int32 GetNumBounces() const { return m_NumBounces; }

		void SetDamageAmount(int32 damage) { m_Damage = damage; }
		void SetNumForks(int32 forks) { m_NumForks = forks; }
		void SetNumBounces(int32 bounces) { m_NumBounces = bounces; }

	private:
		std::string m_ProjectileArchetype;
		int32 m_Damage = 0;
		int32 m_NumBounces = 0;
		int32 m_NumForks = 0;
	};
}