#pragma once

#include "Thistle2D/Definitions.h"
#include "UpgradeTypes.h"

namespace tg
{
	struct PlayerStats final
	{
		PlayerStats()
			: m_HealthBoosts(1)
			, m_DashBoost(1)
			, m_NumProjectiles(1)
			, m_ProjectileSizeBoost(0)
			, m_ProjectileFireRateBoost(0)
			, m_ProjectileSpeedBoost(0)
			, m_ProjectileDamageBoost(0)
			, m_ProjectileBounces(0)
			, m_ProjectileForking(0)
		{
		}
		union
		{
			struct
			{
				int32 m_HealthBoosts;
				int32 m_DashBoost;
				int32 m_NumProjectiles;
				int32 m_ProjectileSizeBoost;
				int32 m_ProjectileFireRateBoost;
				int32 m_ProjectileSpeedBoost;
				int32 m_ProjectileDamageBoost;
				int32 m_ProjectileBounces;
				int32 m_ProjectileForking;
			};
			int32 m_Upgrades[static_cast<int32>(EUpgradeType::_MAX)];
		};
	};
}