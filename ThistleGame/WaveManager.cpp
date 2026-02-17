#include "WaveManager.h"

#include "SpawnerObject.h"

#include "Thistle2D/Blackboard.h"
#include "Thistle2D/GameObjectManager.h"

#include <algorithm>
#include <fstream>
#include <sstream>

void tg::WaveManager::LoadWaves(const std::string& filepath)
{
	m_Waves.clear();
	m_WaveNumber = 0;

	// <wave number> <number of seconds to spawn> <number of enemies to spawn> <type of enemy to spawn>
	std::ifstream file(filepath.c_str());
	if (!file.is_open())
		return;

	std::vector<std::string> fileLines;
	std::string nextLine;
	std::stringstream lineParser;
	int32 highestWaveNumber = 0;
	while (std::getline(file, nextLine))
	{
		lineParser.str(std::string());
		lineParser << nextLine;
		int32 waveNumber = -1;
		lineParser >> waveNumber;
		if (waveNumber > highestWaveNumber)
			highestWaveNumber = waveNumber;
		fileLines.push_back(nextLine);
		nextLine.clear();
	}

	m_Waves.resize(highestWaveNumber);

	for (const std::string& waveDef : fileLines)
	{
		lineParser.str(std::string());
		lineParser << waveDef;
		int32 waveNumber = -1;
		lineParser >> waveNumber;
		Wave& wave = m_Waves[waveNumber - 1];
		SpawnGroup spawnGroup;
		char enemyType = 0;
		lineParser >> spawnGroup.m_SpawnTime >> spawnGroup.m_SpawnCount >> enemyType;

		switch (enemyType)
		{
		case tg::level::s_TileKeys[ETile::ZombieSpawner]:
			spawnGroup.m_SpawnType = ETile::ZombieSpawner;
			break;

		case tg::level::s_TileKeys[ETile::FastZombieSpawner]:
			spawnGroup.m_SpawnType = ETile::FastZombieSpawner;
			break;

		case tg::level::s_TileKeys[ETile::BigZombieSpawner]:
			spawnGroup.m_SpawnType = ETile::BigZombieSpawner;
			break;
		}
		static_assert(tg::ETile::MAX == 10, "update this list here!");

		wave.m_SpawnGroups.push_back(std::move(spawnGroup));
	}

	for (Wave& wave : m_Waves)
	{
		std::sort(wave.m_SpawnGroups.begin(), wave.m_SpawnGroups.end());
	}
}

void tg::WaveManager::Update(float dt)
{
	m_JustFinishedWave = false;
	if (IsFinished())
		return;

	Wave& currentWave = m_Waves[m_WaveNumber];
	if (currentWave.IsDoneSpawning() && !m_AdvanceWave)
		return;

	currentWave.Update(dt);

	if (currentWave.IsDoneSpawning())
	{
		m_AdvanceWave = false;
		m_JustFinishedWave = true;
	}
}

void tg::WaveManager::SpawnPotion()
{
	const char* archetype = tg::level::s_TileArchetypes[tg::ETile::PotionSpawner];
	auto& objectManager = th::GameObjectManager::Instance();
	auto* objectSet(objectManager.GetObjectsByName(std::string(archetype)));
	ASSERT(objectSet);

	auto& blackboard = th::GlobalBlackboard::Instance();
	const int32 potionCount = blackboard.GetValue<int32>(POTION_COUNT);
	if (potionCount > 0)
		return;

	for (auto* gameObject : *objectSet)
	{
		const tg::SpawnerObject* spawner = gameObject->GetAs<tg::SpawnerObject>();
		spawner->Spawn();
	}
}
