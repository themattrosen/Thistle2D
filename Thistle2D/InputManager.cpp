#include "InputManager.h"

#include "GraphicsContext.h"
#include "External/GLFW/glfw3.h"
#include <cstring>

namespace
{
	constexpr bool IsKeyValid(int32 key)
	{
		return key > 0 && key < NUM_KEYS;
	}
}

th::InputManager::InputManager()
	: m_KeysCurr{ 0 }
	, m_KeysPrev{ 0 }
{
}

void th::InputManager::Init()
{
	m_WindowHandle = (GLFWwindow*)GraphicsContext::Instance().GetWindow();
	glfwSetKeyCallback(m_WindowHandle, InputManager::KeyCallback);
	glfwSetMouseButtonCallback(m_WindowHandle, InputManager::MouseButtonCallback);
}

void th::InputManager::Update(float dt)
{
	double x, y;
	glfwGetCursorPos(m_WindowHandle, &x, &y);

	m_MousePosCache = vec2((float)x, (float)y);
	Camera* camera = GraphicsContext::Instance().GetCamera();
	vec2 windowSize = GraphicsContext::Instance().GetWindowSize();
	m_MousePosCache.x -= windowSize.x / 2.f;
	m_MousePosCache.y -= windowSize.y / 2.f;
	m_MousePosCache.y *= -1.f;
	m_MousePosCache *= (1.f / camera->m_Pos.z) * 0.5f;
}

void th::InputManager::LateUpdate()
{
	std::memcpy(m_KeysPrev, m_KeysCurr, sizeof(bool) * NUM_KEYS);
	std::memcpy(m_MouseButtonPrev, m_MouseButtonCurr, sizeof(bool) * MouseButtonCount);
}

void th::InputManager::Exit()
{
}

void th::InputManager::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (IsKeyValid(key))
	{
		if (action == GLFW_RELEASE)
		{
			InputManager::Instance().m_KeysCurr[key - 1] = false;
		}
		else if (action == GLFW_PRESS)
		{
			InputManager::Instance().m_KeysCurr[key - 1] = true;
		}
	}
}

void th::InputManager::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
	if (button == GLFW_MOUSE_BUTTON_LEFT || button == GLFW_MOUSE_BUTTON_RIGHT)
	{
		if (action == GLFW_RELEASE)
		{
			InputManager::Instance().m_MouseButtonCurr[button] = false;
		}
		else if (action == GLFW_PRESS)
		{
			InputManager::Instance().m_MouseButtonCurr[button] = true;
		}
	}
}

bool th::InputManager::IsKeyPressed(EKey key) const
{
	ASSERT(IsKeyValid(key));
	return m_KeysCurr[key - 1] == true;
}

bool th::InputManager::IsKeyTriggered(EKey key) const
{
	ASSERT(IsKeyValid(key));
	return (m_KeysPrev[key - 1] == false && m_KeysCurr[key - 1] == true);
}

bool th::InputManager::IsKeyReleased(EKey key) const
{
	ASSERT(IsKeyValid(key));
	return (m_KeysPrev[key - 1] == true && m_KeysCurr[key - 1] == false);
}

bool th::InputManager::IsMouseButtonPressed(EMouseButton button) const
{
	ASSERT(button != MouseButtonCount);
	return m_MouseButtonCurr[button] == true;
}

bool th::InputManager::IsMouseButtonTriggered(EMouseButton button) const
{
	ASSERT(button != MouseButtonCount);
	return (m_MouseButtonCurr[button] == true && m_MouseButtonPrev[button] == false);
}

bool th::InputManager::IsMouseButtonReleased(EMouseButton button) const
{
	ASSERT(button != MouseButtonCount);
	return (m_MouseButtonCurr[button] == false && m_MouseButtonPrev[button] == true);
}

const vec2& th::InputManager::GetMousePosLocal() const
{
	return m_MousePosCache;
}

vec2 th::InputManager::GetMousePosWorld() const
{
	return m_MousePosCache + th::GraphicsContext::Instance().GetCamera()->GetPosition();
}

const vec2& th::InputManager::GetMouseDragDelta() const
{
	return m_MouseDragDelta;
}
