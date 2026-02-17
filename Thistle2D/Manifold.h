#pragma once

#include "PhysicsCommon.h"
#include "Vec2.h"

namespace th
{
	struct Manifold final
	{
		TShapeID m_A = 0;
		TShapeID m_B = 0;
		float m_Penetration = 0.f;
		vec2 m_Normal; // always points from shape A to shape B

		bool operator<(const Manifold& rhs) const
		{
			if (m_A == rhs.m_A)
			{
				return m_B < rhs.m_B;
			}
			else
			{
				return m_A < rhs.m_A;
			}
		}
	};
}