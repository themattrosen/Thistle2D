#include "GameManager.h"

#include "Thistle2D/Application.h"
#include "Thistle2D/Blackboard.h"
#include "Thistle2D/Definitions.h"
#include "GameDefines.h"
#include "LevelGen.h"

// include all levels here ugh
#include "TestLevel.h"

void tg::GameManager::Init()
{
	InitArchetypes();
	m_LevelUpManager.InitArchetypes();

	// init all levels here
	m_Levels.insert_or_assign(TestLevel::GetLevelID(), new TestLevel());

	m_CurrentLevel = FIRST_LEVEL;
	m_Levels[m_CurrentLevel]->Init();
	m_WaveManager.LoadWaves(m_Levels[m_CurrentLevel]->GetWaveDataPath());
	m_WaveManager.SpawnPotion();

	th::GlobalBlackboard::Instance().SetValue(GAME_PROCESSING_STATE, m_GameState);
}

void tg::GameManager::Update(float dt)
{
	m_Levels[m_CurrentLevel]->Update(dt);
	m_WaveManager.Update(dt);
	m_LevelUpManager.Update(dt);

	auto& blackboard = th::GlobalBlackboard::Instance();
	if (m_GameState == tg::EGameProcessingState::Fighting && m_WaveManager.IsWaveFinished() && blackboard.GetValue<int32>(ENEMY_COUNT) == 0)
	{
		m_GameState = tg::EGameProcessingState::LevelUp;
		blackboard.SetValue(GAME_PROCESSING_STATE, m_GameState);

		m_LevelUpManager.StartSelectingLevelUp();
	}
	else if (m_GameState == tg::EGameProcessingState::LevelUp && m_LevelUpManager.FinishedSelectingLevelUp())
	{
		m_GameState = tg::EGameProcessingState::Fighting;
		blackboard.SetValue(GAME_PROCESSING_STATE, m_GameState);
		m_WaveManager.AdvanceWave();
		m_WaveManager.SpawnPotion();

		if (m_WaveManager.IsFinished())
		{
			m_Levels[m_CurrentLevel]->TransitionState();
		}
	}
}

void tg::GameManager::LateUpdate()
{
	auto* level(m_Levels[m_CurrentLevel]);
	level->LateUpdate();

	if (level->IsTransitioning())
	{
		const TLevelID& nextLevel = level->GetNext();
		level->Exit();

		// no game over state, just quit the app
		if (nextLevel.empty())
		{
			th::Application::Instance().StopRunning();
		}
		else
		{
			m_CurrentLevel = nextLevel;
			//TODO: delete all gameobjects
			//TODO: destroy all archetypes
			m_Levels[m_CurrentLevel]->Init();
			m_WaveManager.LoadWaves(m_Levels[m_CurrentLevel]->GetWaveDataPath());
		}
	}
}

void tg::GameManager::Exit()
{
	m_Levels[m_CurrentLevel]->Exit();
	for (auto&& [levelID, level] : m_Levels)
	{
		delete level;
		level = nullptr;
	}

	m_Levels.clear();
}

void tg::GameManager::InitArchetypes()
{
	tg::level::GenerateArchetypes();
}
