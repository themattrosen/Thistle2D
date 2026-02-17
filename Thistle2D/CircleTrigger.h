#pragma once

#include "Circle.h"
#include "TriggerObject.h"

namespace th
{
	class CircleTrigger : public TriggerObject
	{
	public:
		CircleTrigger(const std::string& name, const TTextureID& texture, const vec2& pos = vec2())
			: TriggerObject(name, texture, new Circle(1.f, vec2()), pos)
		{
		}
		IMPLEMENT_CLONE(CircleTrigger);

		const Circle* GetCircle() const { return dynamic_cast<const Circle*>(m_Shape); }
		void SetRadius(float radius) { Cast()->m_Radius = radius; }
		float GetRadius() const { return GetCircle()->m_Radius; }

	private:
		Circle* Cast() { return dynamic_cast<Circle*>(m_Shape); }
	};
}