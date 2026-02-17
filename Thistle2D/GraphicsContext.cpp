#include "GraphicsContext.h"

#include "Application.h"
#include "Globals.h"
#include "Mesh.h"
#include "Shader.h"
#include "Transform.h"
#include "External/glad/glad.h"
#include "External/GLFW/glfw3.h"

#define IMDD_IMPLEMENTATION
#include "External/imdd/imdd.h"
#include "External/imdd/imdd_draw_gl3.h"

#include <filesystem>

static void framebuffer_size_callback(GLFWwindow* window, int width, int height);

namespace
{
	uint32 CreateDebugColor(const th::vec4& color)
	{
		uint8 r, g, b, a;
		r = uint8(color.r * 255.f);
		g = uint8(color.g * 255.f);
		b = uint8(color.b * 255.f);
		a = uint8(color.a * 255.f);
		const uint32 colorInt = (r << 24) + (g << 16) + (b << 8) + (a);
		return colorInt;
	}
}

void th::GraphicsContext::Init()
{
	// initialize glfw
	glfwInit();

	// initialize window information before window creation
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// create the window

	// use this code for fullscreen
	//GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	//const GLFWvidmode* mode = glfwGetVideoMode(monitor);
	//glfwWindowHint(GLFW_RED_BITS, mode->redBits);
	//glfwWindowHint(GLFW_GREEN_BITS, mode->greenBits);
	//glfwWindowHint(GLFW_BLUE_BITS, mode->blueBits);
	//glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);
	//m_window = glfwCreateWindow(mode->width, mode->height, "Thistle2D", monitor, NULL);

	m_Window = glfwCreateWindow(800, 600, "Thistle2D", NULL, NULL);
	ASSERT(m_Window && "Failed to create window!");

	// set the current window
	glfwMakeContextCurrent(m_Window);

	// set the callback for the window being resized
	glfwSetFramebufferSizeCallback(m_Window, framebuffer_size_callback);

	// init glad
	const int32 loadResult = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
	ASSERT(loadResult && "Failed to initialize GLAD");

	glEnable(GL_DEPTH_TEST);

	m_TextureShader = new Shader("basic");
	m_TextureShader->Use();

	glGenVertexArrays(1, &m_vao);
	glGenBuffers(1, &m_vbo);
	glGenBuffers(1, &m_ebo);

	glBindVertexArray(m_vao);
	glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(s_QuadMeshVerts), s_QuadMeshVerts, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(s_QuadMeshIndices), s_QuadMeshIndices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	m_Camera.m_Pos = vec3(0.f, 0.f, 20.f);
	m_Camera.m_Target = vec3();
	m_Camera.m_Up = vec3(0.f, 1.f, 0.f);

	m_TextureShader->SetMatrix4("view", m_Camera.ViewMatrix());
	const float fovDeg = RAD_TO_DEG(std::atan2f(m_WindowSize.x / 2.f, m_Camera.m_Pos.z) / 2.f);

	m_PerspectiveMatrix = TH_PERSPECTIVE_MATRIX(fovDeg, m_WindowSize.x, m_WindowSize.y, 0.1f, 100.f);
	m_TextureShader->SetMatrix4("perspective", m_PerspectiveMatrix);

	// load all textures
	std::filesystem::path texturePath("Assets/Textures");
	for (auto entryIter = std::filesystem::recursive_directory_iterator(texturePath);
		entryIter != std::filesystem::recursive_directory_iterator();
		++entryIter)
	{
		const std::string fullPath = entryIter->path().string();
		TTextureID textureID = entryIter->path().stem().string();
		Texture newTex(fullPath, textureID);
		m_Textures.insert_or_assign(std::move(textureID), std::move(newTex));
	}
}

void th::GraphicsContext::Update(float dt)
{
	glfwPollEvents();

	if (glfwWindowShouldClose(m_Window))
	{
		g_App->StopRunning();
	}

	if (glfwGetKey(m_Window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(m_Window, true);

	glClearColor(m_ClearColor.r, m_ClearColor.g, m_ClearColor.b, m_ClearColor.a);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	m_Camera.Update(dt);

	m_TextureShader->Use();
	m_TextureShader->SetMatrix4("view", m_Camera.ViewMatrix());
}

void th::GraphicsContext::Exit()
{
	delete m_TextureShader;
	m_TextureShader = nullptr;

	glDeleteVertexArrays(1, &m_vao);
	glDeleteBuffers(1, &m_vbo);
	glDeleteBuffers(1, &m_ebo);

	// close glfw windowing
	glfwTerminate();
}

void th::GraphicsContext::Present()
{
	// debug draw
	{
		Transform t;

		for (const auto& debugLine : m_DebugLines)
		{

		}
		m_DebugLines.clear();

		const uint32 boxTexture = GetTexture("WhiteSquare")->GetRenderID();

		for (const auto& debugBox : m_DebugBoxes)
		{
			t.SetPosition(debugBox.m_Center);
			t.SetScale(debugBox.m_WidthHeight);
			AddDrawItem(t.GetTransformationMatrix(), debugBox.m_Color, boxTexture, 100.f);
		}
		m_DebugBoxes.clear();

		const uint32 circleTexture = GetTexture("WhiteCircle")->GetRenderID();
		for (const auto& debugCircle : m_DebugCircles)
		{
			t.SetPosition(debugCircle.m_Center);
			t.SetScale(vec2(debugCircle.m_Radius, debugCircle.m_Radius));
			AddDrawItem(t.GetTransformationMatrix(), debugCircle.m_Color, boxTexture, 100.f);
		}
		m_DebugCircles.clear();
	}

	// draw game items
	{
		// sort by zorder
		std::sort(m_TextureDrawList.begin(), m_TextureDrawList.end());

		// draw in order
		for (const DrawItem& item : m_TextureDrawList)
		{
			SetupDefaultMesh();
			m_TextureShader->Use();
			m_TextureShader->SetMatrix4("transform", item.m_Transform);
			m_TextureShader->SetVector4("ourColor", item.m_Color);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			glEnable(GL_BLEND);
			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, item.m_TextureID);
			glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
			glBindVertexArray(0);
		}
		m_TextureDrawList.clear();
	}

	glfwSwapBuffers(m_Window);
}

void th::GraphicsContext::SetWindowSize(const vec2& s)
{
	m_WindowSize = s;
	const float fovDeg = RAD_TO_DEG(std::atan2f(m_WindowSize.x / 2.f, m_Camera.m_Pos.z) / 2.f);

	m_PerspectiveMatrix = TH_PERSPECTIVE_MATRIX(fovDeg, m_WindowSize.x, m_WindowSize.y, 0.1f, 100.f);
	m_TextureShader->SetMatrix4("perspective", m_PerspectiveMatrix);
}

const th::Texture* th::GraphicsContext::GetTexture(const TTextureID& id) const
{
	auto findIter = m_Textures.find(id);
	if (findIter == m_Textures.end())
		return nullptr;
	return &findIter->second;
}

void th::GraphicsContext::DrawLine(const vec2& start, const vec2& end, const vec4& color)
{
	DebugLine line;
	line.m_Start = start;
	line.m_End = end;
	line.m_Color = color;
	m_DebugLines.push_back(std::move(line));
}

void th::GraphicsContext::DrawAABB(const vec2& center, const vec2& widthHeight, const vec4& color)
{
	DebugAABB box;
	box.m_Center = center;
	box.m_WidthHeight = widthHeight;
	box.m_Color = color;
	m_DebugBoxes.push_back(std::move(box));
}

void th::GraphicsContext::DrawCircle(const vec2& center, float radius, const vec4& color)
{
	DebugCircle circle;
	circle.m_Center = center;
	circle.m_Radius = radius;
	circle.m_Color = color;
	m_DebugCircles.push_back(std::move(circle));
}

void th::GraphicsContext::SetupDefaultMesh()
{
	glBindVertexArray(m_vao);
}

void th::GraphicsContext::SetWindowTitle(const std::string& windowTitle)
{
	m_WindowTitle = windowTitle;
	glfwSetWindowTitle(m_Window, m_WindowTitle.c_str());
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	(void)window;
	glViewport(0, 0, width, height);
	th::GraphicsContext::Instance().SetWindowSize(vec2((float)width, (float)height));
}