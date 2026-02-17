#include "SpawnerObject.h"

#include "Thistle2D/GameObjectFactory.h"
#include "Thistle2D/GameObjectManager.h"

tg::SpawnerObject::SpawnerObject(
	const std::string& spawnerName,
	const std::string& spawnArchetype, 
	const std::string& spawnName, 
	float spawnRadius, 
	float spawnCountRadiusModifier)
	: th::MoveableObject(spawnerName)
	, m_SpawnArchetype(spawnArchetype)
	, m_SpawnName(spawnName)
	, m_SpawnRadius(spawnRadius)
	, m_SpawnCountRadiusModifier(spawnCountRadiusModifier)
{
	if (m_SpawnName.empty())
		m_SpawnName = m_SpawnArchetype;
	ASSERT(m_SpawnArchetype.empty() == false);
}

void tg::SpawnerObject::Spawn(int32 spawnCount) const
{
	const float spawnRadius = m_SpawnRadius + static_cast<float>(spawnCount) * m_SpawnCountRadiusModifier;
	for (int32 i = 0; i < spawnCount; ++i)
	{
		auto* spawnedObject = th::GameObjectFactory::Instance().CreateAs<th::MoveableObject>(m_SpawnArchetype, m_SpawnName);
		const vec2 localSpawnOffset(RAND_FLOAT(-spawnRadius, spawnRadius), RAND_FLOAT(-spawnRadius, spawnRadius));
		spawnedObject->SetPosition(GetPosition() + localSpawnOffset);

		th::GameObjectManager::Instance().AddObject(spawnedObject);
	}
}
