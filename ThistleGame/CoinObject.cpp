#include "CoinObject.h"

#include "GameDefines.h"
#include "LevelCommon.h"
#include "Thistle2D/Blackboard.h"
#include "Thistle2D/Circle.h"
#include "Thistle2D/GameObjectManager.h"

namespace
{
	constexpr float s_HoverSpeed = 0.5f;
	constexpr float s_TargetOffset = 0.2f;
}

tg::CoinObject::CoinObject(const th::TTextureID& texture)
	: th::CircleTrigger("Coin", texture)
{
}

void tg::CoinObject::Init()
{
	th::CircleTrigger::Init();
	const int32 value = th::GlobalBlackboard::Instance().GetValue<int32>(COLLECTIBLE_COUNT);
	const int32 newValue = value + 1;
	th::GlobalBlackboard::Instance().SetValue(COLLECTIBLE_COUNT, newValue);
}

void tg::CoinObject::OnActivated()
{
	th::CircleTrigger::OnActivated();
	m_BasePosition = GetPosition();
}

void tg::CoinObject::Exit()
{
	th::CircleTrigger::Exit();
	const int32 currentCount = th::GlobalBlackboard::Instance().GetValue<int32>(COLLECTIBLE_COUNT);
	th::GlobalBlackboard::Instance().SetValue(COLLECTIBLE_COUNT, currentCount - 1);
}

void tg::CoinObject::Update(float dt)
{
	m_LocalOffset.y = s_TargetOffset * std::sin(m_AngleAccum);
	m_AngleAccum += dt * s_HoverSpeed * 2.f * M_PI;

	SetPosition(m_BasePosition + m_LocalOffset);

	th::CircleTrigger::Update(dt);
}

void tg::CoinObject::OnCollisionStart(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape)
{
	th::CircleTrigger::OnCollisionStart(obj, otherShape, myShape);
	if (!obj->HasTag(th::ETag::t_Player))
		return;

	th::GameObjectManager::Instance().DestroyObject(this);
}
