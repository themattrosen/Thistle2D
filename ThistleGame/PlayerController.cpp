#include "PlayerController.h"

#include "EnemyObject.h"
#include "GameStateTypes.h"
#include "PotionObject.h"
#include "Thistle2D/Application.h"
#include "Thistle2D/Blackboard.h"
#include "Thistle2D/GraphicsContext.h"
#include "Thistle2D/InputManager.h"

#include <sstream>

namespace
{
	constexpr float s_MoveSpeed = 5.f;
	constexpr float s_DashSpeed = 20.f;
	constexpr float s_DashCooldown = 3.f;
	constexpr float s_DashTime = 0.25f;
	constexpr float s_DashRechargeTime = 1.f;
	constexpr float s_AnimNegOffsetDeg = -5.f;
	constexpr float s_AnimPosOffsetDeg = 5.f;
	constexpr int32 s_DefaultMaxHealth = 5;

	constexpr float s_CollectedTimer = 0.5f;
	constexpr float s_DamagedTimer = 0.5f;
	constexpr float s_HealedTimer = 0.5f;
	const th::vec4 s_StartingCollectedColor(1.f, 1.f, 0.f, 1.f);
	const th::vec4 s_StartingDamagedColor(1.f, 0.f, 0.f, 1.f);
	const th::vec4 s_StartingHealingColor(0.f, 1.f, 0.f, 1.f);
}

tg::PlayerController::PlayerController(const th::TTextureID& texture)
	: th::PhysicalObject(PLAYER_NAME, texture, vec2(), PLAYER_MASS)
	, m_AnimController(s_AnimNegOffsetDeg, s_AnimPosOffsetDeg, GetRotation())
	, m_Health(s_DefaultMaxHealth)
{}

void tg::PlayerController::Init()
{
	th::PhysicalObject::Init();
	UpdateBlackboard(th::GlobalBlackboard::Instance());
	m_RegularColor = GetColor();
}

void tg::PlayerController::Exit()
{
	th::PhysicalObject::Exit();
}

void tg::PlayerController::OnActivated()
{
	th::PhysicalObject::OnActivated();
}

void tg::PlayerController::OnDeactivated()
{
	th::PhysicalObject::OnDeactivated();
}

void tg::PlayerController::Update(float dt)
{
	auto& blackboard = th::GlobalBlackboard::Instance();
	if (blackboard.GetValue<tg::EGameProcessingState>(GAME_PROCESSING_STATE) != tg::EGameProcessingState::Fighting)
		return;

	PlayerStats stats = blackboard.GetValue<PlayerStats>(PLAYER_STATS);

	auto& inputManager = th::InputManager::Instance();
	vec2 velocityDir = GetCurrentVelocityDirection();

	bool dashTriggered = false;
	if (inputManager.IsKeyPressed(th::EKey::KeySpace))
	{
		dashTriggered = true;
	}

	float desiredMoveSpeed = 1.f;
	velocityDir.Normalize();

	if (m_DashState.m_CooldownTimer > 0.f)
		m_DashState.m_CooldownTimer -= dt;
	if (m_DashState.m_DashRechargeTimer > 0.f)
	{
		m_DashState.m_DashRechargeTimer -= dt;
	}
	else if (m_DashState.m_NumDashes > 0)
	{
		--m_DashState.m_NumDashes;
		m_DashState.m_DashRechargeTimer = s_DashRechargeTime;
	}

	float rotationOffset = 0.f;

	switch (m_State)
	{
	case EPlayerState::Idle:
		if (velocityDir.SquareLength() > 0.f)
		{
			if (dashTriggered && m_DashState.m_CooldownTimer <= 0 && m_DashState.m_NumDashes < stats.m_DashBoost)
			{
				m_State = EPlayerState::Dashing;
				desiredMoveSpeed = SetupNewDash(velocityDir, stats);
			}
			else
			{
				m_State = EPlayerState::Walking;
				desiredMoveSpeed = s_MoveSpeed;
			}
		}
		break;

	case EPlayerState::Walking:
	{
		if (velocityDir.SquareLength() > 0.f)
		{
			if (dashTriggered && m_DashState.m_CooldownTimer <= 0 && m_DashState.m_NumDashes < stats.m_DashBoost)
			{
				m_State = EPlayerState::Dashing;
				desiredMoveSpeed = SetupNewDash(velocityDir, stats);
			}
			else
			{
				desiredMoveSpeed = s_MoveSpeed;
			}

			vec2 scale = GetScale();
			scale.x = std::abs(scale.x) * th::Sign(velocityDir.x);
			SetScale(scale);
		}
		else
		{
			m_State = EPlayerState::Idle;
			desiredMoveSpeed = 0.f;
		}

		rotationOffset = m_AnimController.GetUpdatedRotation(dt, desiredMoveSpeed);
	} break;

	case EPlayerState::Dashing:
	{
		if (m_DashState.m_Timer <= 0.f)
		{
			if (velocityDir.SquareLength() > 0.f)
			{
				m_State = EPlayerState::Walking;
				desiredMoveSpeed = s_MoveSpeed;
			}
			else
			{
				m_State = EPlayerState::Idle;
				desiredMoveSpeed = 0.f;
			}
		}
		else
		{
			m_DashState.m_Timer -= dt;
			velocityDir = m_DashState.m_Direction;
			desiredMoveSpeed = m_DashState.m_Speed;
			const float factor = m_DashState.m_Timer / s_DashCooldown;
			m_DashState.m_Speed = LERP_FLOAT(m_DashState.m_Speed, s_MoveSpeed, factor);

			vec2 scale = GetScale();
			scale.x = std::abs(scale.x) * th::Sign(velocityDir.x);
			SetScale(scale);
		}

		rotationOffset = m_AnimController.GetUpdatedRotation(dt, desiredMoveSpeed);
	} break;
	}
	
	SetVelocity(velocityDir * desiredMoveSpeed);
	SetRotation(rotationOffset);

	UpdateColor(dt);

	th::PhysicalObject::Update(dt);
	UpdateBlackboard(blackboard);

	std::stringstream windowTitle;
	windowTitle << "Thistle2D Demo: Player Health [" << m_Health.GetCurrentHealth() << "] Coins Collected [" << m_CoinsCollected << "]";
	th::GraphicsContext::Instance().SetWindowTitle(windowTitle.str());
}

void tg::PlayerController::OnCollisionStart(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape)
{
	if (obj->HasTag(th::ETag::t_Enemy))
	{
		const EnemyObject* enemy = obj->GetAs<EnemyObject>();
		DoDamage(enemy->GetDamage());
	}
	else if (obj->HasTag(th::ETag::t_Collectible))
	{
		m_Collected = true;
		++m_CoinsCollected;
	}
	else if (obj->HasTag(th::ETag::t_Potion))
	{
		const PotionObject* potion = obj->GetAs<PotionObject>();
		DoHealing(potion->GetHealingAmount());
	}
}

void tg::PlayerController::OnCollisionEnded(th::GameObject* obj, const th::Shape* otherShape, const th::Shape* myShape)
{
}

void tg::PlayerController::DoDamage(int32 damage) 
{
	if (m_DamagedTimer > 0.f || m_State == EPlayerState::Dashing)
		return;

	m_Health.DoDamage(damage); 
	m_WasDamaged = true; 

	if (m_Health.IsDead())
	{
		th::Application::Instance().StopRunning();
	}
}

void tg::PlayerController::DoHealing(int32 healing) 
{ 
	m_Health.DoHealing(healing); 
	m_WasHealed = true; 
}

void tg::PlayerController::UpdateBlackboard(th::GlobalBlackboard& blackboard)
{
	blackboard.SetValue(PLAYER_POSITION, GetPosition());
	blackboard.SetValue(PLAYER_ROTATION, GetRotation());
	blackboard.SetValue(PLAYER_SCALE, GetScale());
	blackboard.SetValue(PLAYER_IS_DASHING, m_State == EPlayerState::Dashing);
	blackboard.SetValue(PLAYER_CAN_FIRE, CanFire());
	blackboard.SetValue(PLAYER_HEALTH, m_Health.GetCurrentHealth());
	blackboard.SetValue(PLAYER_COINS, m_CoinsCollected);
}

void tg::PlayerController::UpdateColor(float dt)
{
	auto color = GetColor();

	if (m_WasHealed)
	{
		m_HealedTimer = s_HealedTimer;
		color = s_StartingHealingColor;
		m_DamagedTimer = 0.f;
		m_CollectedTimer = 0.f;
		m_WasHealed = false;
	}

	// update healing color
	if (m_HealedTimer > 0.f)
	{
		color = LERP_VEC4(s_StartingHealingColor, m_RegularColor, (s_HealedTimer - m_HealedTimer) / s_HealedTimer);
		m_HealedTimer -= dt;
	}

	if (m_WasDamaged)
	{
		m_DamagedTimer = s_DamagedTimer;
		color = s_StartingDamagedColor;
		m_HealedTimer = 0.f;
		m_CollectedTimer = 0.f;
		m_WasDamaged = false;

		th::GraphicsContext::Instance().GetCamera()->SetCameraShake(0.5f, 5);
	}

	// update damaged color
	if (m_DamagedTimer > 0.f)
	{
		color = LERP_VEC4(s_StartingDamagedColor, m_RegularColor, (s_DamagedTimer - m_DamagedTimer) / s_DamagedTimer);
		m_DamagedTimer -= dt;
	}

	if (m_Collected)
	{
		m_CollectedTimer = s_CollectedTimer;
		color = s_StartingCollectedColor;
		m_HealedTimer = 0.f;
		m_DamagedTimer = 0.f;
		m_Collected = false;
	}

	// update collected color
	if (m_CollectedTimer > 0.f)
	{
		color = LERP_VEC4(s_StartingCollectedColor, m_RegularColor, (s_CollectedTimer - m_CollectedTimer) / s_CollectedTimer);
		m_CollectedTimer -= dt;
	}

	SetColor(color);
}

vec2 tg::PlayerController::GetCurrentVelocityDirection() const
{
	auto& inputManager = th::InputManager::Instance();
	vec2 velocityDir;

	if (inputManager.IsKeyPressed(th::EKey::KeyW))
	{
		velocityDir.y = 1.f;
	}
	else if (inputManager.IsKeyPressed(th::EKey::KeyS))
	{
		velocityDir.y = -1.f;
	}
	else
	{
		velocityDir.y = 0.f;
	}

	if (inputManager.IsKeyPressed(th::EKey::KeyA))
	{
		velocityDir.x = -1.f;
	}
	else if (inputManager.IsKeyPressed(th::EKey::KeyD))
	{
		velocityDir.x = 1.f;
	}
	else
	{
		velocityDir.x = 0.f;
	}

	return velocityDir.Normalize();
}

float tg::PlayerController::SetupNewDash(const vec2& dir, const PlayerStats& stats)
{
	m_DashState.m_Timer = s_DashTime;
	++m_DashState.m_NumDashes;
	if(m_DashState.m_NumDashes == stats.m_DashBoost)
		m_DashState.m_CooldownTimer = s_DashCooldown;

	m_DashState.m_DashRechargeTimer = s_DashRechargeTime;
	m_DashState.m_Direction = dir;
	m_DashState.m_Speed = s_DashSpeed;

	return m_DashState.m_Speed;
}
