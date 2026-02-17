#include "TestLevel.h"

#include "LevelGen.h"
#include "Thistle2D/GraphicsContext.h"
#include "Thistle2D/InputManager.h"

#include "CoinObject.h"
#include "Zombie.h"
#include "SpawnerObject.h"
#include "Thistle2D/GameObjectFactory.h"
#include "Thistle2D/GameObjectManager.h"

namespace
{
	constexpr const char* s_LevelMap = "Assets/LevelMaps/TestLevel.level";
	constexpr const char* s_WaveData = "Assets/WaveMaps/TestWaveMap.txt";
}

void tg::TestLevel::InitArchetypes()
{
	
}

void tg::TestLevel::Create()
{
	[[maybe_unused]] const bool result = tg::level::CreateLevel(s_LevelMap);
	ASSERT(result);

}

void tg::TestLevel::Update(float dt)
{
	if (th::InputManager::Instance().IsKeyReleased(th::EKey::KeyC))
	{
		const auto* spawners = th::GameObjectManager::Instance().GetObjectsByName("ZombieSpawner");
		if (!spawners)
			return;

		for (const th::GameObject* obj : *spawners)
		{
			const tg::SpawnerObject* spawner = obj->GetAs<SpawnerObject>();
			spawner->Spawn(2);
		}
	}
	if (th::InputManager::Instance().IsKeyReleased(th::EKey::KeyP))
	{
		const auto* spawners = th::GameObjectManager::Instance().GetObjectsByName("PotionSpawner");
		if (!spawners)
			return;

		for (const th::GameObject* obj : *spawners)
		{
			const tg::SpawnerObject* spawner = obj->GetAs<SpawnerObject>();
			spawner->Spawn(1);
		}
	}
}

const std::string tg::TestLevel::GetWaveDataPath() const
{
	return std::string(s_WaveData);
}
