#include "Application.h"

#include "FramerateManager.h"
#include "GameInterface.h"
#include "Globals.h"
#include "GraphicsContext.h"

th::Application::Application()
{
	ASSERT(g_App == nullptr);
	g_App = this;
}

void th::Application::Run(const AppSettings& settings)
{
	m_Settings = settings;
	if (!m_Settings.m_GameInterface)
		return;

	m_IsRunning = true;

	Init();

	while (IsRunning())
	{
		Update();
	}

	Exit();
}

void th::Application::Init()
{
	for (th::Context* context : g_Contexts)
	{
		context->Init();
	}

	// init game
	m_Settings.m_GameInterface->Init();

	FrameRateManager::DT();
}

void th::Application::Exit()
{
	// shut down game
	m_Settings.m_GameInterface->Exit();

	// shut down global systems
	for (auto riter = g_Contexts.rbegin(); riter != g_Contexts.rend(); ++riter)
	{
		Context* context(*riter);
		context->Exit();
	}
}

void th::Application::Update()
{
	float dt = FrameRateManager::DT();
	const float secondsPerFrame = 1.f / m_Settings.m_FramesPerSecond;

	m_UnalteredFrameTime = dt;

	// busy wait until accumulated enough time elapsed
	while (dt < secondsPerFrame)
	{
		dt += FrameRateManager::DT();
	}

	// handle case frame was longer than desired
	if (dt > secondsPerFrame)
		dt = secondsPerFrame;

	// update order:
	// global contexts -> game -> game late -> contexts late -> render

	for (Context* context : g_Contexts)
	{
		context->Update(dt);
	}

	// update game
	m_Settings.m_GameInterface->Update(dt);
	m_Settings.m_GameInterface->LateUpdate();

	for (Context* context : g_Contexts)
	{
		context->LateUpdate();
	}

	th::GraphicsContext::Instance().Present();
}
