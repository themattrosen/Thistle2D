#pragma once

#include "Thistle2D/Definitions.h"
#include "Thistle2D/Vec2.h"
#include "GameDefines.h"

namespace tg
{
	enum ETile : uint8
	{
		Floor,
		LeftWall,
		RightWall,
		Wall,
		Pillar,
		Character,
		ZombieSpawner,
		FastZombieSpawner,
		BigZombieSpawner,
		PotionSpawner,
		MAX
	};

	constexpr vec2 s_TileSize(2.f, 2.f);

	namespace level
	{
		constexpr char s_TileKeys[tg::ETile::MAX] =
		{
			' ',
			'L',
			'R',
			'W',
			'P',
			'C',
			'Z',
			'F',
			'B',
			'H'
		};

		constexpr const char* s_TileArchetypes[tg::ETile::MAX] =
		{
			"Floor",
			"LeftWall",
			"RightWall",
			"Wall",
			"Pillar",
			PLAYER_NAME,
			"ZombieSpawner",
			"FastZombieSpawner",
			"BigZombieSpawner",
			"PotionSpawner"
		};

		constexpr bool s_NeedsFloorTile[tg::ETile::MAX] =
		{
			false,	// Floor,
			false,	// LeftWall,
			false,	// RightWall,
			false,	// Wall,
			true,	// Pillar,
			true,	// Character,
			true,	// ZombieSpawner
			true,	// FastZombieSpawner,
			true,	// BigZombieSpawner
			true,	// PotionSpawner
		};

		static_assert(tg::ETile::MAX == 10, "update this list here!");
	}
}
