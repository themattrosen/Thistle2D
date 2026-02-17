#pragma once

#include "Camera.h"
#include "Context.h"
#include "Texture.h"
#include "Sprite.h"

#include <unordered_map>
#include <string>

struct GLFWwindow;

namespace th
{
	class Shader;

	class GraphicsContext final : public th::ContextSingleton<GraphicsContext>
	{
	public:
		void Init() override;
		void Update(float dt) override;
		void Exit() override;

		void Present();

		void* GetWindow() { return m_Window; }
		const Shader* GetTextureShader() const { return m_TextureShader; }
		Camera* GetCamera() { return &m_Camera; }

		const vec2& GetWindowSize() const { return m_WindowSize; }
		void SetWindowSize(const vec2& s);

		const vec4& GetBackgroundColor() const { return m_ClearColor; }
		void SetBackgroundColor(const vec4& color) { m_ClearColor = color; }

		const Texture* GetTexture(const TTextureID& id) const;

		void AddDrawItem(const mat4& transform, const vec4& color, uint32 textureID, float zorder)
		{
			m_TextureDrawList.push_back(DrawItem{ .m_Transform = transform, .m_Color = color, .m_TextureID = textureID, .m_ZOrder = zorder });
		}

		// debug draw
		void DrawLine(const vec2& start, const vec2& end, const vec4& color);
		void DrawAABB(const vec2& center, const vec2& widthHeight, const vec4& color);
		void DrawCircle(const vec2& center, float radius, const vec4& color);

		void SetupDefaultMesh();

		void SetWindowTitle(const std::string& windowTitle);

	private:
		GLFWwindow* m_Window;
		Shader* m_TextureShader;
		Camera m_Camera;
		mat4 m_PerspectiveMatrix;

		std::unordered_map<TTextureID, Texture> m_Textures;

		uint32 m_vbo;
		uint32 m_vao;
		uint32 m_ebo;

		vec2 m_WindowSize{ 800, 600 };
		vec4 m_ClearColor{ 0.0f, 0.0f, 0.0f, 1.f };
		
		std::string m_WindowTitle;

		struct DrawItem
		{
			mat4 m_Transform;
			vec4 m_Color;
			uint32 m_TextureID;
			float m_ZOrder = 0.f;

			bool operator<(const DrawItem& rhs) const { return m_ZOrder > rhs.m_ZOrder; }
		};
		std::vector<DrawItem> m_TextureDrawList;

		struct DebugLine
		{
			vec2 m_Start, m_End;
			vec4 m_Color;
		};

		struct DebugAABB
		{
			vec2 m_Center, m_WidthHeight;
			vec4 m_Color;
		};

		struct DebugCircle
		{
			vec2 m_Center;
			float m_Radius;
			vec4 m_Color;
		};
		std::vector<DebugLine> m_DebugLines;
		std::vector<DebugAABB> m_DebugBoxes;
		std::vector<DebugCircle> m_DebugCircles;
	};
}