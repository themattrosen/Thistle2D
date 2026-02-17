#pragma once

#include "Thistle2D/GameInterface.h"
#include "GameStateTypes.h"
#include "Level.h"
#include "LevelUpManager.h"
#include "WaveManager.h"

#include <unordered_map>

namespace tg
{
	class GameManager final : public th::GameInterface
	{
	public:
		void Init() override;
		void Update(float dt) override;
		void LateUpdate() override;
		void Exit() override;

	private:
		std::unordered_map<TLevelID, Level*> m_Levels;
		void InitArchetypes();

		TLevelID m_CurrentLevel;

		WaveManager m_WaveManager;
		LevelUpManager m_LevelUpManager;
		tg::EGameProcessingState m_GameState = tg::EGameProcessingState::Fighting;
	};
}
