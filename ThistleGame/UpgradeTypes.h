#pragma once

#include "LevelCommon.h"
#include "Thistle2D/Vec2.h"

namespace tg
{
	enum EUpgradeType : uint8
	{
		HealthUpgrade,
		DashUpgrade,
		ProjectileCount,
		ProjectileSize,
		ProjectileRate,
		ProjectileSpeed,
		ProjectileDamage,
		ProjectileBounces,
		ProjectileForking,
		_MAX
	};

	enum class EUpgradeSelectPosition
	{
		Left,
		Center,
		Right,
		None
	};

	const vec2 s_DefaultCardScale = tg::s_TileSize * 2.f;

	constexpr const char* s_UpgradeArchetypes[tg::EUpgradeType::_MAX] =
	{
		"HealthUpgrade",
		"DashUpgrade",
		"ProjectileCountUpgrade",
		"ProjectileSizeUpgrade",
		"ProjectileRateUpgrade",
		"ProjectileSpeedUpgrade",
		"ProjectileDamageUpgrade",
		"ProjectileBouncesUpgrade",
		"ProjectileForkingUpgrade"
	};

	constexpr const char* s_UpgradeTextures[tg::EUpgradeType::_MAX] =
	{
		"HealthUpgrade",
		"ExtraDash",
		"MoreProjectiles",
		"BiggerProjectiles",
		"FasterFireRate",
		"FasterProjectiles",
		"MoreDamage",
		"ExtraBounce",
		"ForkUpgrade"
	};
	static_assert(tg::EUpgradeType::_MAX == 9, "update this list here!");

	constexpr const char* s_UpgradeSelectPositionName[static_cast<int32>(tg::EUpgradeSelectPosition::Right) + 1] =
	{
		"Left",
		"Center",
		"Right"
	};
}