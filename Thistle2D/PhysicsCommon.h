#pragma once

#include "Definitions.h"

namespace th
{
	using TShapeID = int32;
	constexpr TShapeID s_InvalidShapeID = -1;

	enum class EShapeType : uint8
	{
		None = 0, // used to denote body has no collider
		Circle,
		AABB,
		MAX
	};

	enum EPhysicsGroup : uint32
	{
		None = 0,
		Default = BIT(0),
		Terrain = BIT(1),
		Characters = BIT(2),
		Player = BIT(3),
		NPC = BIT(4),
		Projectiles = BIT(5),
		Collectible = BIT(6),
	};

	constexpr uint32 s_ExpectedMaxObjects = 256;

	constexpr float s_Restitution = 0.1f;
}