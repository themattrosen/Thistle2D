#include "UpgradeCardObject.h"

#include "GameDefines.h"

#include "Thistle2D/Blackboard.h"
#include "Thistle2D/Math.h"
#include "Thistle2D/GameObjectManager.h"

namespace
{
	constexpr float s_VerticalOffset = 0.5f;
	constexpr float s_HorizontalOffset = 0.5f;
	constexpr float s_ScaleWobbleSpeed = 1.f;
	constexpr float s_WobblePositionOffset = 0.2f;
	constexpr float s_WobbleScaleOffset = 0.2f;
	constexpr float s_WasNotSelectedScale = 0.05f;
	constexpr float s_WasNotSelectedOffset = -0.5f;
	constexpr float s_WasNotSelectedShrinkSpeed = 10.f;
	constexpr float s_WasNotSelectedMoveSpeed = 10.f;
	constexpr float s_IsSelectedOffset = 0.5f;
	constexpr float s_IsSelectedScale = 1.5f;
	constexpr float s_IsSelectedGrowSpeed = 10.f;
	constexpr float s_IsSelectedMoveSpeed = 10.f;
	constexpr float s_IsSelectedLifetime = 2.f;
}

tg::UpgradeCardObject::UpgradeCardObject(const std::string& name, const th::TTextureID& texture, tg::EUpgradeType upgradeType)
	: th::RenderableObject(name, texture)
	, m_UpgradeType(upgradeType)
{
	SetScale(s_DefaultCardScale);
}

void tg::UpgradeCardObject::Init()
{
	base::Init();
	SetPosition(GetTargetPosition());
	auto& blackboard = th::GlobalBlackboard::Instance();
	const int32 numCardsActive = blackboard.GetValue<int32>(UPGRADE_CARDS_ACTIVE);
	blackboard.SetValue<int32>(UPGRADE_CARDS_ACTIVE, numCardsActive + 1);
}

void tg::UpgradeCardObject::Exit()
{
	base::Exit();
	auto& blackboard = th::GlobalBlackboard::Instance();
	const int32 numCardsActive = blackboard.GetValue<int32>(UPGRADE_CARDS_ACTIVE);
	blackboard.SetValue<int32>(UPGRADE_CARDS_ACTIVE, numCardsActive - 1);
}

void tg::UpgradeCardObject::OnActivated()
{
	base::OnActivated();
}

void tg::UpgradeCardObject::OnDeactivated()
{
	base::OnDeactivated();
}

void tg::UpgradeCardObject::Update(float dt)
{
	base::Update(dt);

	vec2 basePosition = GetTargetPosition();
	const vec2 currentPosition = GetPosition();
	const vec2 currentScale = GetScale();

	if (m_IsSelected)
	{
		const vec2 targetScale(s_DefaultCardScale * s_IsSelectedScale);
		const vec2 targetPosition = basePosition + vec2(0.f, s_IsSelectedOffset);

		if (th::NearlyEqual(targetScale, currentScale, 0.01f) && th::NearlyEqual(currentPosition, targetPosition, 0.01f))
		{
			m_IsSelectedTimer += dt;
			if (m_IsSelectedTimer >= s_IsSelectedLifetime)
			{
				th::GameObjectManager::Instance().DestroyObject(this);
			}
		}

		const vec2 newPosition = LERP_VEC2(currentPosition, targetPosition, dt * s_IsSelectedMoveSpeed);
		const vec2 newScale = LERP_VEC2(currentScale, targetScale, dt * s_IsSelectedGrowSpeed);

		SetPosition(newPosition);
		SetScale(newScale);
	}
	else if (m_WasNotSelected)
	{
		const vec2 targetScale(s_WasNotSelectedScale, s_WasNotSelectedScale);
		const vec2 targetPosition = basePosition + vec2(0.f, s_WasNotSelectedOffset);

		if (th::NearlyEqual(targetScale, currentScale) && th::NearlyEqual(currentPosition, targetPosition))
		{
			th::GameObjectManager::Instance().DestroyObject(this);
		}

		const vec2 newPosition = LERP_VEC2(currentPosition, targetPosition, dt * s_WasNotSelectedMoveSpeed);
		const vec2 newScale = LERP_VEC2(currentScale, targetScale, dt * s_WasNotSelectedShrinkSpeed);
		SetPosition(newPosition);
		SetScale(newScale);
	}
	else if (!m_IsHovered)
	{
		const vec2 currentPosition = GetPosition();
		const vec2 targetScale = s_DefaultCardScale;
		if (!th::NearlyEqual(targetScale, currentScale) || !th::NearlyEqual(basePosition, currentPosition))
		{
			const vec2 newScale = LERP_VEC2(currentScale, targetScale, dt * 2.f);
			SetScale(newScale);

			const vec2 newPosition = LERP_VEC2(currentPosition, basePosition, dt);
			SetPosition(newPosition);
		}
	}
	else
	{
		const float localOffset = s_WobblePositionOffset * std::sin(m_ExpandAmount);
		const float scaleOffset = s_WobbleScaleOffset * std::sin(m_ExpandAmount);
		m_ExpandAmount += dt * s_ScaleWobbleSpeed * 2.f * M_PI;

		SetScale(s_DefaultCardScale + vec2(scaleOffset, scaleOffset));
		SetPosition(basePosition + vec2(0.f, localOffset));
	}
}

void tg::UpgradeCardObject::Select()
{
	m_IsSelected = true;
}

void tg::UpgradeCardObject::WasNotSelected()
{
	m_WasNotSelected = true;
}

void tg::UpgradeCardObject::Hover()
{
	m_IsHovered = true;
}

void tg::UpgradeCardObject::UnHover()
{
	m_IsHovered = false;
}

vec2 tg::UpgradeCardObject::GetTargetPosition()
{
	const vec2 scale = tg::s_DefaultCardScale;
	auto& blackboard = th::GlobalBlackboard::Instance();
	const vec2 playerPosition = blackboard.GetValue<vec2>(PLAYER_POSITION);
	vec2 selectPosOffset(0.f, 1.f);
	switch (m_SelectPosition)
	{
	case EUpgradeSelectPosition::Left:
		selectPosOffset.x = -1.f;
		break;
	case EUpgradeSelectPosition::Right:
		selectPosOffset.x = 1.f;
		break;
	}

	const float horizontalOffset = scale.x * selectPosOffset.x + s_HorizontalOffset * selectPosOffset.x;
	const float verticalOffset = s_VerticalOffset + scale.y * selectPosOffset.y;

	const vec2 finalPosition = playerPosition + vec2(horizontalOffset, verticalOffset);
	return finalPosition;
}
