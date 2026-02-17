#pragma once
#include "Context.h"
#include "Definitions.h"

namespace th
{
	class GameInterface;

	struct AppSettings
	{
		float m_FramesPerSecond = 60.f;
		GameInterface* m_GameInterface = nullptr;
	};

	class Application : public ContextSingleton<Application>
	{
	public:
		Application();
		~Application() = default;

		void Run(const AppSettings& settings);
		bool IsRunning() const { return m_IsRunning; }
		void StopRunning() { m_IsRunning = false; }
		const AppSettings& GetSettings() const { return m_Settings; }
		float GetUnalteredFrameTime() const { return m_UnalteredFrameTime; }
		void Init() override;
		void Exit() override;

	private:
		void Update();

		bool m_IsRunning = false;
		AppSettings m_Settings;
		float m_UnalteredFrameTime = 0.f;

	};
}