#include "ProjectileObject.h"

#include "Thistle2D/GameObjectManager.h"

tg::ProjectileObject::ProjectileObject(const th::TTextureID& texture, const std::string& projectileArchetype)
	: th::PhysicalObject("Projectile", texture)
	, m_ProjectileArchetype(projectileArchetype)
{
}

void tg::ProjectileObject::OnActivated()
{
	th::PhysicalObject::OnActivated();
}

void tg::ProjectileObject::OnDeactivated()
{
	th::PhysicalObject::OnDeactivated();
}

void tg::ProjectileObject::OnCollisionStart(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape)
{
	th::GameObjectManager::Instance().DestroyObject(this);
}

void tg::ProjectileObject::Update(float dt)
{
	th::PhysicalObject::Update(dt);
}


