#pragma once

#include "Thistle2D/Transform.h"

namespace tg
{
	class AnimController
	{
	public:
		AnimController(float negOffsetDeg, float posOffsetDeg, float currentRotation)
			: m_NegOffsetDeg(negOffsetDeg)
			, m_PosOffsetDeg(posOffsetDeg)
			, m_TargetRotation(m_PosOffsetDeg)
			, m_CurrentRotation(currentRotation)
		{}

		float GetUpdatedRotation(float dt, float moveSpeed)
		{
			const float factor = moveSpeed * dt * 10.f;
			m_CurrentRotation = LERP_FLOAT(m_CurrentRotation, m_TargetRotation, factor);

			// handle changing target
			if ((m_TargetRotation > 0.f && m_CurrentRotation >= m_TargetRotation) ||
				(m_TargetRotation < 0.f && m_CurrentRotation <= m_TargetRotation))
			{
				if (th::NearlyEqual(m_TargetRotation, m_NegOffsetDeg))
				{
					m_TargetRotation = m_PosOffsetDeg;
				}
				else
				{
					m_TargetRotation = m_NegOffsetDeg;
				}
			}
			
			return m_CurrentRotation;
		}

	private:
		float m_NegOffsetDeg = 0.f;
		float m_PosOffsetDeg = 0.f;

		float m_CurrentRotation = 0.f;
		float m_TargetRotation = 0.f;
	};
}