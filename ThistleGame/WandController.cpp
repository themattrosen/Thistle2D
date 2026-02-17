#include "WandController.h"

#include "GameDefines.h"
#include "GameStateTypes.h"
#include "ProjectileObject.h"
#include "Stats.h"
#include "Thistle2D/Blackboard.h"
#include "Thistle2D/GameObjectFactory.h"
#include "Thistle2D/GameObjectManager.h"
#include "Thistle2D/GraphicsContext.h"
#include "Thistle2D/InputManager.h"

namespace
{
	constexpr float s_BaseFireTimer = 1.f;
	constexpr float s_FireRateBoostIncrement = 0.08f;
	constexpr vec2 s_LocalOffset(0.4f, -0.2f);
	constexpr vec2 s_ProjectileSpawnOffset(0.15f, 0.15f);
	constexpr float s_RotationOffset = -30.f;

	constexpr float s_BaseProjectileSpeed = 5.f;
	constexpr float s_ProjectileSpeedBoostIncrement = 2.f;

	constexpr vec2 s_BaseProjectileSize(0.25f, 0.25f);
	constexpr vec2 s_ProjectileSizeIncrement(0.1f, 0.1f);

	constexpr int32 s_BaseProjectileDamage = 1;
	constexpr int32 s_ProjectileDamageIncrement = 1;

	constexpr float s_SpawnAngleDiff = 10.f;
}

tg::WandController::WandController(const th::TTextureID& texture, const std::string& projectileArchetype)
	: th::RenderableObject("Wand", texture)
	, m_ProjectileArchetype(projectileArchetype)
{
}

void tg::WandController::Init()
{
	th::RenderableObject::Init();
	UpdateBlackboard();
}

void tg::WandController::Exit()
{
	th::RenderableObject::Exit();
}

void tg::WandController::Update(float dt)
{
	th::RenderableObject::Update(dt);
	auto& blackboard = th::GlobalBlackboard::Instance();
	if (blackboard.GetValue<tg::EGameProcessingState>(GAME_PROCESSING_STATE) != tg::EGameProcessingState::Fighting)
		return;

	std::optional<PlayerStats> stats = blackboard.TryGetValue<PlayerStats>(PLAYER_STATS);
	if (!stats)
		return;

	auto& inputManager = th::InputManager::Instance();

	// update direction/transform
	{
		const vec2 playerPosition = blackboard.GetValue<vec2>(PLAYER_POSITION);
		const vec2 playerScale = blackboard.GetValue<vec2>(PLAYER_SCALE);
		const float rotation = blackboard.GetValue<float>(PLAYER_ROTATION);
		// rotate local point around player position
		const float s = std::sin(DEG_TO_RAD(rotation));
		const float c = std::cos(DEG_TO_RAD(rotation));
		const vec2 localPosition(th::Sign(playerScale.x) * s_LocalOffset.x, s_LocalOffset.y);
		const float rotatedX = localPosition.x * c - localPosition.y * s;
		const float rotatedY = localPosition.x * s + localPosition.y * c;

		const vec2 finalPos(rotatedX + playerPosition.x, rotatedY + playerPosition.y);
		const float localRotation = rotation + s_RotationOffset * th::Sign(playerScale.x);

		SetPosition(finalPos);
		SetRotation(localRotation);
	}

	// update target direction
	{
		// in screen coordinates, (0, 0) being the center of the screen.
		const vec2 mousePos = inputManager.GetMousePosWorld();
		const vec2 axis = mousePos - GetPosition();
		m_TargetDirection = axis.Normalized();
	}

	// update firing
	if (m_FireTimer > 0.f)
	{
		m_FireTimer -= dt;
	}
	else if(inputManager.IsMouseButtonPressed(th::EMouseButton::MouseLeft) && CanPlayerFire())
	{
		HandleFire(*stats);
	}
}

void tg::WandController::UpdateBlackboard()
{
}

void tg::WandController::HandleFire(const PlayerStats& stats)
{
	auto& factory = th::GameObjectFactory::Instance();
	auto& manager = th::GameObjectManager::Instance();

	// reset timer
	m_FireTimer = (s_BaseFireTimer - static_cast<float>(stats.m_ProjectileFireRateBoost) * s_FireRateBoostIncrement);

	// calculate projectile velocity
	const float projectileVelocity = s_BaseProjectileSpeed + (static_cast<float>(stats.m_ProjectileSpeedBoost) * s_ProjectileSpeedBoostIncrement);

	// calculate projectile size
	const vec2 projectileSize(s_BaseProjectileSize + (s_ProjectileSizeIncrement * static_cast<float>(stats.m_ProjectileSizeBoost)));

	// calculate projectile damage
	const int32 projectileDamage = s_BaseProjectileDamage + (s_ProjectileDamageIncrement * stats.m_ProjectileDamageBoost);

	// starting position
	const vec2 startingPosition = GetPosition() + s_ProjectileSpawnOffset * th::Sign(GetScale().x);

	// projectile angle calculations
	const float startingAngle = (stats.m_NumProjectiles % 2 != 0) ? 0.f : -s_SpawnAngleDiff / 2.f;

	// start the angle at the far end and increment to the other far end
	float currentAngle = startingAngle - static_cast<float>(stats.m_NumProjectiles - 1) * 0.5f * s_SpawnAngleDiff;

	const float baseTargetAngle = RAD_TO_DEG(std::atan2f(m_TargetDirection.y, m_TargetDirection.x));

	// for each projectile to spawn
	for (int32 i = 0; i < stats.m_NumProjectiles; ++i)
	{
		// calculate starting position and direction
		const float targetAngle = baseTargetAngle + currentAngle;
		const vec2 targetDir(std::cos(DEG_TO_RAD(targetAngle)), 
			std::sin(DEG_TO_RAD(targetAngle)));
		currentAngle += s_SpawnAngleDiff;

		// create the projectile
		ProjectileObject* projectile = factory.CreateAs<ProjectileObject>(m_ProjectileArchetype, "Projectile");

		// set values (velocity, size, position, damage)
		projectile->SetPosition(startingPosition);
		projectile->SetScale(projectileSize);
		projectile->ModifyShape("Collider")->GetAs<th::Circle>()->m_Radius = projectileSize.x;
		projectile->SetDamageAmount(projectileDamage);
		projectile->SetVelocity(targetDir * projectileVelocity);

		// set stats values (num bounces, forking count)
		projectile->SetNumBounces(stats.m_ProjectileBounces);
		projectile->SetNumForks(stats.m_ProjectileForking);

		// add projectile to the world
		manager.AddObject(projectile);
	}
}

bool tg::WandController::CanPlayerFire() const
{
	auto canFire = th::GlobalBlackboard::Instance().TryGetValue<bool>(PLAYER_CAN_FIRE);
	if (canFire.has_value() && *canFire)
		return *canFire;

	return false;
}
