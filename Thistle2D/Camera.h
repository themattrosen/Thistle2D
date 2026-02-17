#pragma once

#include "Math.h"
#include "Vec2.h"

namespace th
{
	class Camera final
	{
	public:
		mat4 ViewMatrix() const
		{
			vec2 pos = vec2(m_Pos.x, m_Pos.y) + m_ShakeJigglePos;
			vec2 target = vec2(m_Target.x, m_Target.y) + m_ShakeJigglePos;
			return glm::lookAt(vec3(pos.x, pos.y, m_Pos.z), vec3(target.x, target.y, m_Target.z), m_Up);
		}

		void SetCameraShake(float time, int32 factor)
		{
			m_ShakeTimeRemaining = time;
			m_ShakeFactor = factor;
		}

		void SetPosition(const vec2& pos)
		{
			m_Pos = vec3(pos.x, pos.y, m_Pos.z);
			m_Target = vec3(pos.x, pos.y, m_Target.z);
		}

		vec2 GetPosition() const
		{
			return vec2(m_Pos.x, m_Pos.y);
		}

		void Update(float dt)
		{
			if (m_ShakeTimeRemaining > 0.f)
			{
				int32 sign = 1;
				int32 s = RAND_BETWEEN(0, 100);
				if (s > 50) sign = -1;
				m_ShakeJigglePos.x = (float)sign * dt * (float)RAND_BETWEEN(0, m_ShakeFactor);
				m_ShakeJigglePos.y = (float)sign * dt * (float)RAND_BETWEEN(0, m_ShakeFactor);
				m_ShakeTimeRemaining -= dt;
			}
		}

		vec3 m_Pos;
		vec3 m_Target;
		vec3 m_Up;

		int32 m_ShakeFactor;
		float m_ShakeTimeRemaining;
		vec2 m_ShakeJigglePos;
	};
}