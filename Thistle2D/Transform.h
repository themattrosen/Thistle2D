#pragma once

#include "Math.h"
#include "Vec2.h"

namespace th
{
	class Transform final
	{
	public:
		Transform(const vec2& position = vec2(0.f, 0.f), float rotation = 0.f, const vec2& scale = vec2(1.f, 1.f))
			: m_Position(position), m_Scale(scale), m_Rotation(rotation) {}

		const vec2& GetPosition() const { return m_Position; }
		void SetPosition(const vec2& val) { m_Position = val; }

		const vec2& GetScale() const { return m_Scale; }
		void SetScale(const vec2& val) { m_Scale = val; }

		// stored in degrees
		const float& GetRotation() const { return m_Rotation; }
		void SetRotation(float val)
		{
			if (val > 360.f) val -= 360.f;
			else if (val < -360.f) val += 360.f;
			m_Rotation = val;
		}

		mat4 GetTransformationMatrix() const
		{
			mat4 trans = mat4(1.f);
			trans = glm::translate(trans, vec3(m_Position.x, m_Position.y, 0.f));
			trans = glm::rotate(trans, DEG_TO_RAD(m_Rotation), vec3(0.f, 0.f, 1.f));
			trans = glm::scale(trans, vec3(m_Scale.x, m_Scale.y, 0.f));

			return std::move(trans);
		}

	private:
		vec2 m_Position;
		vec2 m_Scale;
		float m_Rotation;
	};
}