#include "Globals.h"

#include "Blackboard.h"
#include "Definitions.h"
#include "GameObjectFactory.h"
#include "GameObjectManager.h"
#include "GraphicsContext.h"
#include "EventManager.h"
#include "InputManager.h"
#include "PhysicsWorld.h"

namespace th
{
	Application* g_App = nullptr;

	std::vector<Context*> g_Contexts
	{
		&th::GraphicsContext::Instance(),
		&th::InputManager::Instance(),
		&th::PhysicsWorld::Instance(),
		&th::GlobalBlackboard::Instance(),
		&th::GameObjectManager::Instance(),
		&th::EventManager::Instance(),
		&th::GameObjectFactory::Instance()
	};
}