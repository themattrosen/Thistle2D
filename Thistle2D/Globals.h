#pragma once

#include <vector>

namespace th
{
	class Application;
	extern Application* g_App;

	class Context;
	extern std::vector<Context*> g_Contexts;
}