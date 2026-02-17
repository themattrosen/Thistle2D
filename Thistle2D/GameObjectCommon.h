#pragma once

#include "Definitions.h"
#include <unordered_set>

namespace th
{
	using TObjectID = int32;
	constexpr TObjectID s_InvalidObjectID = -1;

	enum ETag
	{
		t_Player = BIT(0),
		t_Wall = BIT(1),
		t_Enemy = BIT(2),
		t_Projectile = BIT(3),
		t_Potion = BIT(4),
		t_Collectible = BIT(5),
		// add more here
	};

	constexpr int32 s_ExpectedMaxGameObjects = 128;

	class GameObject;
	using TGameObjectSet = std::unordered_set<GameObject*>;
}