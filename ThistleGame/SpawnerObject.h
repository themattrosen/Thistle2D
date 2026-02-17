#pragma once

#include "Thistle2D/MoveableObject.h"
#include "Thistle2D/Event.h"
#include "Thistle2D/EventListener.h"

namespace tg
{
	EVENT_TYPE(SpawnWaveEvent, int32 m_WaveNum);

	class SpawnerObject : public th::MoveableObject
	{
	public:
		SpawnerObject(
			const std::string& spawnerName,
			const std::string& spawnArchetype,
			const std::string& spawnName,
			float spawnRadius,
			float spawnCountRadiusModifier);
		IMPLEMENT_CLONE(SpawnerObject);
		void Spawn(int32 spawnCount = 1) const;

	private:
		std::string m_SpawnArchetype;
		std::string m_SpawnName;
		float m_SpawnRadius;
		float m_SpawnCountRadiusModifier;
	};
}