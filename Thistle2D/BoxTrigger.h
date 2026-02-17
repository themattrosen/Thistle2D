#pragma once

#include "AABB.h"
#include "TriggerObject.h"

namespace th
{
	class BoxTrigger : public TriggerObject
	{
	public:
		BoxTrigger(const std::string& name, const TTextureID& texture, const vec2& pos = vec2())
			: TriggerObject(name, texture, new AABB(1.f, 1.f, vec2()), pos)
		{
		}
		IMPLEMENT_CLONE(BoxTrigger);

		const AABB* GetBox() const { return dynamic_cast<const AABB*>(m_Shape); }
		void SetWidth(float width) { Cast()->m_Width = width; }
		float GetWidth() const { return GetBox()->m_Width; }
		void SetHeight(float height) { Cast()->m_Height = height; }
		float GetHeight() const { return GetBox()->m_Height; }

	private:
		AABB* Cast() { return dynamic_cast<AABB*>(m_Shape); }
	};
}