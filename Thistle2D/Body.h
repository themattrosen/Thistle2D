#pragma once

#include "PhysicsCommon.h"
#include "Transform.h"
#include "Vec2.h"

namespace th
{
	struct Body
	{
		Body(Transform* transform, float mass)
			: m_Transform(transform)
		{
			if (NearlyEqual(mass, 0.f))
				SetIsStatic(true);
			else
				SetMass(mass);
		}

		void SetIsStatic(bool isStatic)
		{
			m_IsStatic = isStatic;
			if (m_IsStatic)
			{
				SetMass(0.f);
			}
			else
			{
				SetMass(1.f);
			}
		}

		void SetMass(float mass)
		{
			m_Mass = mass;
			m_InvMass = !NearlyEqual(m_Mass, 0.f) ? 1.f / m_Mass : 0.f;
		}

		void ApplyImpulse(const vec2& force)
		{
			m_Velocity += force * m_InvMass;
		}

		Transform* m_Transform;
		vec2 m_Velocity;
		float m_Mass = 0.f;
		float m_InvMass = 0.f;
		bool m_IsStatic = false;

		void Update(float dt)
		{
			if (m_IsStatic)
				return;

			vec2 position = m_Transform->GetPosition();
			position += m_Velocity * dt;
			m_Transform->SetPosition(position);
		}
	};
}