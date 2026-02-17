#pragma once

#include "UpgradeTypes.h"

#include "Thistle2D/GameObjectCommon.h"

#include <string>
#include <vector>

namespace tg
{
	class LevelUpManager final
	{
	public:
		void InitArchetypes();

		void Update(float dt);

		void StartSelectingLevelUp() { m_JustStarted = true; }
		bool FinishedSelectingLevelUp() const { return m_SelectingLevelUp == false; }

	private:
		bool m_SelectingLevelUp = false;
		bool m_JustStarted = false;
		EUpgradeSelectPosition m_CurrentHovered = EUpgradeSelectPosition::None;
		bool m_FinishedSelecting = false;

		th::TObjectID m_ObjectIds[static_cast<int32>(tg::EUpgradeSelectPosition::Right) + 1];
	};
}
