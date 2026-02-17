#pragma once

#include "Definitions.h"

namespace th
{
	class IAllocator
	{
	public:
		virtual void* Allocate(uint64 numBytes) = 0;
		virtual void Free(void* mem) = 0;

		template<typename T>
		T* Allocate() { return Allocate(sizeof(T)); }

		template<typename T>
		void Free(T* ptr) { Free(ptr); }
	};
}