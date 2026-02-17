#include "EnemyObject.h"

tg::EnemyObject::EnemyObject(
	const std::string& name, 
	const th::TTextureID& texture, 
	float mass, 
	int32 maxHealth, 
	float animOffsetNeg, 
	float animOffsetPos, 
	float animCurrRotation)
	: th::PhysicalObject(name, texture, vec2(), mass)
	, m_Health(maxHealth)
	, m_AnimController(animOffsetNeg, animOffsetPos, animCurrRotation)
{
}

void tg::EnemyObject::OnCollisionStart(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape)
{
	th::PhysicalObject::OnCollisionStart(obj, otherShape, myShape);

	if (obj->HasTag(th::ETag::t_Player))
	{
		OnCollideWithPlayer(obj);
	}
	else if (obj->HasTag(th::ETag::t_Projectile))
	{
		OnCollideWithProjectile(obj);
	}
}
