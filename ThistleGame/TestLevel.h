#pragma once

#include "Level.h"

namespace tg
{
	class TestLevel final : public tg::Level
	{
	public:
		TestLevel() 
			: Level(GetLevelID()) 
		{}
		void InitArchetypes() override;
		void Create() override;
		void Update(float dt) override;

		static TLevelID GetLevelID() { return "TestLevel"; }
		const std::string GetWaveDataPath() const;
	};
}