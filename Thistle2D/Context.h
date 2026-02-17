#pragma once

#include "Definitions.h"
#include "Singleton.h"

namespace th
{
	class Context
	{
	public:
		virtual void Init() = 0;
		virtual void Exit() = 0;

		virtual void Update(float dt) { (void)dt; }
		virtual void LateUpdate() {}
	};

	// register in Globals.cpp
	template<typename T>
	class ContextSingleton : public th::Singleton<T>, public Context
	{};
}