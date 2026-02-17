#include "Wave.h"

#include "LevelCommon.h"
#include "SpawnerObject.h"
#include "Thistle2D/GameObjectManager.h"

namespace
{
	void HandleSpawn(const tg::SpawnGroup& spawnGroup)
	{
		int32 numSpawns = 0;
		const char* archetype = tg::level::s_TileArchetypes[spawnGroup.m_SpawnType];
		auto& objectManager = th::GameObjectManager::Instance();
		auto* objectSet = objectManager.GetObjectsByName(std::string(archetype));
		ASSERT(objectSet);

		const int32 objectSetCount = objectSet->size();
		int32 objectSetIndex = RAND_BETWEEN(0, objectSetCount - 1);
		while (numSpawns < spawnGroup.m_SpawnCount)
		{
			auto it = objectSet->begin();
			for (int32 i = 0; i < objectSetIndex; ++i)
				++it;

			auto* spawnerBase = *it;
			const tg::SpawnerObject* spawnerObject = spawnerBase->GetAs<tg::SpawnerObject>();
			spawnerObject->Spawn();

			++numSpawns;
			objectSetIndex = (objectSetIndex + 1) % objectSetCount;
		}
	}
}

void tg::Wave::Update(float dt)
{
	m_CurrentTime += dt;

	while(!IsDoneSpawning() && m_CurrentTime >= m_SpawnGroups[m_StartingIndex].m_SpawnTime)
	{
		const auto& spawnGroup = m_SpawnGroups[m_StartingIndex++];
		HandleSpawn(spawnGroup);
	}
}

bool tg::SpawnGroup::operator<(const SpawnGroup& rhs) const noexcept
{
	return m_SpawnTime < rhs.m_SpawnTime;
}
