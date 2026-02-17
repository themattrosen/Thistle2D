#include "Zombie.h"

#include "CoinObject.h"
#include "GameDefines.h"
#include "ProjectileObject.h"
#include "Thistle2D/Blackboard.h"
#include "Thistle2D/GameObjectFactory.h"
#include "Thistle2D/GameObjectManager.h"

namespace
{
	constexpr float s_Mass = 3.f;
	constexpr int32 s_MaxHealth = 3;
	constexpr float s_AnimNegOffset = -2.f;
	constexpr float s_AnimPosOffset = 7.f;

	constexpr float s_SpawnTime = 0.8f;
	constexpr float s_ReelTime = 0.5f;
	constexpr float s_MoveSpeed = 1.f;
	constexpr float s_DetectionRange = 15.f;
	constexpr float s_ReelSpeed = 3.f;
	constexpr float s_DyingTime = 1.f;
	constexpr float s_CoinSpawnRadius = 0.4f;
}

tg::Zombie::Zombie(const std::string& name, const th::TTextureID& texture, int32 coinsOnDeath)
	: tg::EnemyObject(
		name, 
		texture, 
		s_Mass, 
		s_MaxHealth, 
		s_AnimNegOffset, 
		s_AnimPosOffset, 
		GetRotation())
	, m_MoveSpeed(s_MoveSpeed)
	, m_DetectionRange(s_DetectionRange)
	, m_CoinsOnDeath(coinsOnDeath)
{
}

void tg::Zombie::Init()
{
	tg::EnemyObject::Init();

	auto color = GetColor();
	m_RegularColor = color;
	color.a = 0.f;
	SetColor(color);
	m_State = EState::Spawning;

	const int32 currentCount = th::GlobalBlackboard::Instance().GetValue<int32>(ENEMY_COUNT);
	th::GlobalBlackboard::Instance().SetValue<int32>(ENEMY_COUNT, currentCount + 1);
}

void tg::Zombie::Exit()
{
	tg::EnemyObject::Exit();
	const int32 currentCount = th::GlobalBlackboard::Instance().GetValue<int32>(ENEMY_COUNT);
	th::GlobalBlackboard::Instance().SetValue<int32>(ENEMY_COUNT, currentCount - 1);
}

void tg::Zombie::Update(float dt)
{
	tg::EnemyObject::Update(dt);

	float rotation = 0.f;

	switch (m_State)
	{
	case EState::Spawning:
	{
		m_SpawnTimer += dt;	
		auto color = GetAlpha();

		if (m_SpawnTimer >= s_SpawnTime)
		{
			color.a = 1.f;
			m_State = EState::Following;
		}

		SetColor(color);
	} break;
	case EState::Following:
	{
		const vec2 playerPosition = th::GlobalBlackboard::Instance().GetValue<vec2>(PLAYER_POSITION);
		const vec2 playerPosDiff = playerPosition - GetPosition();
		if (playerPosDiff.SquareLength() >= th::Sqr(m_DetectionRange))
			SetVelocity(vec2());
		else
		{
			const vec2 playerDir = playerPosDiff.Normalized() * GetMoveSpeed();
			SetVelocity(playerDir);
		}

		rotation = m_AnimController.GetUpdatedRotation(dt, GetMoveSpeed() + 2.f);
	} break;
	case EState::Reeling:
	{
		if (m_SpawnTimer < s_SpawnTime)
		{
			m_SpawnTimer += dt;
			auto color = GetAlpha();
			if (m_SpawnTimer >= s_SpawnTime)
			{
				color.a = 1.f;
			}
		}

		m_ReelingTimer -= dt;

		auto color = GetColor();
		const th::vec4 startingColor(1.f, 0.f, 0.f, 1.f);
		color = LERP_VEC4(startingColor, m_RegularColor, (s_ReelTime - m_ReelingTimer) / s_ReelTime);
		SetColor(color);

		SetVelocity(m_ReelDirection * m_ReelSpeed);
		m_ReelSpeed = LERP_FLOAT(s_ReelSpeed, 0.f, (s_ReelTime - m_ReelingTimer) / s_ReelTime);

		rotation = m_AnimController.GetUpdatedRotation(dt, m_ReelSpeed * 4.f);

		if (m_ReelingTimer <= 0.f)
		{
			m_State = EState::Following;
		}
	} break;
	case EState::Dying:
	{
		if (m_DyingTimer >= s_DyingTime)
		{
			SpawnCoins();
			th::GameObjectManager::Instance().DestroyObject(this);
		}
		else
		{
			m_DyingTimer += dt;

			rotation = m_AnimController.GetUpdatedRotation(dt, s_ReelSpeed * 6.f);
		}
	}
	}

	SetRotation(rotation);
}

void tg::Zombie::OnCollideWithPlayer(th::GameObject* player)
{
	if (m_State == EState::Reeling)
		return;

	HandleDamage(1);
}

void tg::Zombie::OnCollideWithProjectile(th::GameObject* obj)
{
	if (m_State == EState::Reeling)
		return;

	ProjectileObject* projectile = dynamic_cast<ProjectileObject*>(obj);
	ASSERT(projectile);
	HandleDamage(projectile->GetDamageAmount());
}

th::vec4 tg::Zombie::GetAlpha() const
{
	auto color = GetColor();
	color.a = LERP_FLOAT(0.f, 1.f, m_SpawnTimer / s_SpawnTime);
	return color;
}

void tg::Zombie::HandleDamage(int32 damage)
{
	m_Health.DoDamage(damage);

	if (m_Health.IsDead())
	{
		m_State = EState::Dying;
		auto* shape = ModifyShape("Collider");
		ASSERT(shape);
		if (!shape) return;
		shape->RemoveMask(th::EPhysicsGroup::Player);
		shape->RemoveMask(th::EPhysicsGroup::Projectiles);
	}
	else
	{
		m_State = EState::Reeling;
		m_ReelingTimer = s_ReelTime;
		m_ReelDirection = GetVelocity().Normalized() * -1.f;
		m_ReelSpeed = s_ReelSpeed;
	}

	auto color = GetColor();
	color.r = 1.f;
	color.g = 0.f;
	color.b = 0.f;
	SetColor(color);
}

void tg::Zombie::SpawnCoins()
{
	auto& factory = th::GameObjectFactory::Instance();
	auto& manager = th::GameObjectManager::Instance();
	for (int32 i = 0; i < m_CoinsOnDeath; ++i)
	{
		const vec2 spawnOffset(RAND_FLOAT(-s_CoinSpawnRadius, s_CoinSpawnRadius), RAND_FLOAT(-s_CoinSpawnRadius, s_CoinSpawnRadius));
		tg::CoinObject* coin = factory.CreateAs<tg::CoinObject>(COIN_ARCHETYPE, COIN_ARCHETYPE);
		coin->SetPosition(GetPosition() + spawnOffset);
		manager.AddObject(coin);
	}
}
