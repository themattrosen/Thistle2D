#pragma once

#include "MoveableObject.h"
#include "Sprite.h"

namespace th
{
	class RenderableObject : public th::MoveableObject
	{
	public:
		RenderableObject(const std::string& name, const TTextureID& texture, const vec2& pos = vec2(), const vec4& color = vec4(1.f))
			: MoveableObject(name, pos)
			, m_Sprite(texture, GetTransform(), color)
		{
		}
		RenderableObject(const RenderableObject& rhs)
			: MoveableObject(rhs)
			, m_Sprite(rhs.m_Sprite)
		{
			m_Sprite.SetTransform(GetTransform());
		}
		IMPLEMENT_CLONE(RenderableObject);

		void Draw() override
		{
			m_Sprite.Draw();
		}

		Sprite* GetSprite() { return &m_Sprite; }
		void SetColor(const vec4& color) { m_Sprite.SetColor(color); }
		const vec4& GetColor() const { return m_Sprite.GetColor(); }

		void SetTexture(const TTextureID& texture) { m_Sprite.SetTexture(texture); }
		const TTextureID& GetTextureID() const { return m_Sprite.GetTextureID(); }

		float GetZOrder() const { return m_Sprite.GetZOrder(); }
		void SetZOrder(float z) { m_Sprite.SetZOrder(z); }

	private:
		Sprite m_Sprite;
	};
}