#pragma once

#include "Context.h"

#include <any>
#include <optional>
#include <unordered_map>

namespace th
{
	class Blackboard
	{
	public:
		template<typename T>
		void SetValue(const char* name, const T& value)
		{
			m_Items[name] = value;
		}

		template<typename T>
		T GetValue(const char* name)
		{
			auto findIter = m_Items.find(name);
			ASSERT(findIter != m_Items.end());
			if (findIter != m_Items.end())
			{
				return std::any_cast<T>(findIter->second);
			}

			return T();
		}

		template<typename T>
		std::optional<T> TryGetValue(const char* name)
		{
			auto findIter = m_Items.find(name);
			if (findIter != m_Items.end())
			{
				return std::any_cast<T>(findIter->second);
			}

			return std::nullopt;
		}

		void Clear()
		{
			m_Items.clear();
		}
	private:
		std::unordered_map<const char*, std::any> m_Items;
	};

	class GlobalBlackboard final 
		: public ContextSingleton<GlobalBlackboard>
		, public Blackboard
	{
	public:
		void Init() override {}
		void Exit() override
		{
			Clear();
		}
	};
}