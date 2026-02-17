#pragma once

#include "Definitions.h"
#include "Math.h"
#include "Texture.h"

namespace th
{
	class Shader;
	class Transform;

	class Sprite final
	{
	public:
		Sprite(const TTextureID& textureID, const Transform* transform, const vec4& color = vec4(1.f));

		void Draw();

		void SetColor(const vec4& color) { m_Color = color; }
		const vec4& GetColor() const { return m_Color; }

		void SetTransform(const Transform* transform) { m_Transform = transform; }
		const Transform* GetTransform() const { return m_Transform; }

		void SetShader(const Shader* shader) { m_Shader = shader; }
		const Shader* GetShader() const { return m_Shader; }

		const TTextureID& GetTextureID() const { return m_Texture->GetID(); }
		void SetTexture(const TTextureID& texture);

		float GetZOrder() const { return m_ZOrder; }
		void SetZOrder(float z) { m_ZOrder = z; }

	private:
		vec4 m_Color;
		float m_ZOrder = 0.f;
		const Transform* m_Transform = nullptr;
		const Shader* m_Shader = nullptr;
		const Texture* m_Texture = nullptr;
	};
}