#pragma once

#include "IAllocator.h"
#include <cstdlib>

namespace th
{
	class DefaultAllocator final : public IAllocator
	{
	public:
		void* Allocate(uint64 numBytes) override final
		{
			return malloc(numBytes);
		}

		void Free(void* ptr) override final
		{
			ASSERT(ptr != nullptr && "FATAL: trying to free a nullptr");
			free(ptr);
		}
	};
}
