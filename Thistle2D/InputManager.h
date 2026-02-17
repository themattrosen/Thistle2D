#pragma once

#include "Context.h"
#include "Definitions.h"
#include "Vec2.h"

struct GLFWwindow;

namespace th
{
	enum EKey
	{
		KeyQ = 81,
		KeyW = 87,
		KeyE = 69,
		KeyR = 82,
		KeyT = 84,
		KeyY = 89,
		KeyU = 85,
		KeyI = 73,
		KeyO = 79,
		KeyP = 80,
		KeyA = 65,
		KeyS = 83,
		KeyD = 68,
		KeyF = 70,
		KeyG = 71,
		KeyH = 72,
		KeyJ = 74,
		KeyK = 75,
		KeyL = 76,
		KeyZ = 90,
		KeyX = 88,
		KeyC = 67,
		KeyV = 86,
		KeyB = 66,
		KeyN = 78,
		KeyM = 77,
		Key1 = 49,
		Key2 = 50,
		Key3 = 51,
		Key4 = 52,
		Key5 = 53,
		Key6 = 54,
		Key7 = 55,
		Key8 = 56,
		Key9 = 57,
		Key0 = 58,
		KeySpace = 32,
		KeyEscape = 256,
	};

	enum EMouseButton
	{
		MouseLeft = 0,
		MouseRight = 1,

		MouseButtonCount
	};

#define NUM_KEYS 256

	class InputManager : public ContextSingleton<InputManager>
	{
	public:
		InputManager();

		void Init() override;
		void Update(float dt) override;
		void LateUpdate() override;
		void Exit() override;

		static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
		static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);

		bool IsKeyPressed(EKey key) const;
		bool IsKeyTriggered(EKey key) const;
		bool IsKeyReleased(EKey key) const;

		bool IsMouseButtonPressed(EMouseButton button) const;
		bool IsMouseButtonTriggered(EMouseButton button) const;
		bool IsMouseButtonReleased(EMouseButton button) const;

		const vec2& GetMousePosLocal() const;
		vec2 GetMousePosWorld() const;
		const vec2& GetMouseDragDelta() const;

	private:
		GLFWwindow* m_WindowHandle;

		bool m_KeysCurr[NUM_KEYS];
		bool m_KeysPrev[NUM_KEYS];

		bool m_MouseButtonCurr[MouseButtonCount];
		bool m_MouseButtonPrev[MouseButtonCount];

		vec2 m_MousePosCache;
		vec2 m_MouseDragDelta;
	};
}