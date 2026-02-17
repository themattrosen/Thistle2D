#include "Sprite.h"

#include "GraphicsContext.h"
#include "Shader.h"
#include "Transform.h"

#include "External/glad/glad.h"

th::Sprite::Sprite(const TTextureID& textureID, const Transform* transform, const vec4& color)
	: m_Color(color)
	, m_Transform(transform)
	, m_Shader(GraphicsContext::Instance().GetTextureShader())
	, m_Texture(GraphicsContext::Instance().GetTexture(textureID))
{
}

void th::Sprite::Draw()
{
	if (!m_Transform || !m_Shader || !m_Texture)
		return;

	GraphicsContext::Instance().AddDrawItem(m_Transform->GetTransformationMatrix(), m_Color, m_Texture->GetRenderID(), m_ZOrder);
}

void th::Sprite::SetTexture(const TTextureID& texture)
{
	m_Texture = GraphicsContext::Instance().GetTexture(texture);
	ASSERT(m_Texture);
}
