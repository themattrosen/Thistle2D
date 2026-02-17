#pragma once

#include "Wave.h"

#include <string>
#include <vector>


namespace tg
{
	class WaveManager final
	{
	public:
		void LoadWaves(const std::string& filepath);

		void Update(float dt);

		bool IsFinished() const { return m_WaveNumber >= m_Waves.size(); }
		bool IsWaveFinished() const { return IsFinished() || m_Waves[m_WaveNumber].IsDoneSpawning(); }
		bool JustFinishedWave() const { return m_JustFinishedWave; }
		void AdvanceWave() { m_AdvanceWave = true; m_WaveNumber++; }
		void SpawnPotion();

	private:
		std::vector<Wave> m_Waves;
		int32 m_WaveNumber = 0;
		bool m_AdvanceWave = true;
		bool m_JustFinishedWave = false;
	};
}