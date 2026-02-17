#pragma once

#include "LevelCommon.h"
#include "Thistle2D/Vec2.h"
#include <string>
#include <vector>

namespace th
{
	class GameObject;
}

namespace tg::level
{
	void GenerateArchetypes();

	struct TilePosition
	{
		ETile m_Tile;
		vec2 m_Position;
	};

	th::GameObject* Generate(tg::ETile tileKey, const vec2& pos = vec2());

	bool ReadLevelMap(const std::string& levelMapPath, std::vector<TilePosition>& out_TilePositions);

	bool CreateLevel(const std::string& levelMapPath);
}