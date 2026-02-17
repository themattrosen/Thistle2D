#pragma once

#include "Thistle2D/Definitions.h"
#include "LevelCommon.h"
#include <vector>

namespace tg
{
	struct SpawnGroup
	{
		float m_SpawnTime = 0.f;
		int32 m_SpawnCount = 0;
		ETile m_SpawnType = ETile::ZombieSpawner;
		
		bool operator<(const SpawnGroup& rhs) const noexcept;
	};

	struct Wave final
	{
		float m_CurrentTime = 0.f;
		uint32 m_StartingIndex = 0;
		std::vector<SpawnGroup> m_SpawnGroups;

		bool IsDoneSpawning() const { return m_StartingIndex == m_SpawnGroups.size(); }

		void Update(float dt);
	};
}