#pragma once

#include "Definitions.h"
#include <variant>
#include <vector>

namespace th
{
	template<typename T>
	class RecyclingList final
	{
		using TFreeIndexType = int32;
		using TListElement = std::variant<T, TFreeIndexType>;
		using TList = std::vector<TListElement>;
		static constexpr TFreeIndexType s_InvalidIndex = -1;
	public:
		using TIndexType = int32;

		RecyclingList() = default;
		~RecyclingList() = default;
		RecyclingList(RecyclingList&&) = default;
		RecyclingList& operator=(RecyclingList&&) = default;

		T& Create(T&& val, TIndexType& out_id)
		{
			if (m_FirstFreeIndex == s_InvalidIndex)
			{
				out_id = static_cast<TIndexType>(m_List.size());
				m_List.push_back(std::move(val));
				return std::get<T>(m_List.back());
			}
			else
			{
				out_id = m_FirstFreeIndex;
				TFreeIndexType nextFreeIndex = std::get<TFreeIndexType>(m_List[m_FirstFreeIndex]);
				m_FirstFreeIndex = nextFreeIndex;

				m_List[out_id].emplace<T>(std::move(val));
				return std::get<T>(m_List[out_id]);
			}
		}

		void Recycle(TIndexType id)
		{
			if (id >= static_cast<TIndexType>(m_List.size()) || id < 0)
				return;

			m_List[id].emplace<TFreeIndexType>(m_FirstFreeIndex);
			m_FirstFreeIndex = id;
		}

		T& Get(TIndexType id)
		{
			return std::get<T>(m_List[id]);
		}

		const T& Get(TIndexType id) const
		{
			return std::get<T>(m_List[id]);
		}

		void Clear()
		{
			m_List.clear();
			m_FirstFreeIndex = s_InvalidIndex;
		}

		void Reserve(int32 numElements)
		{
			m_List.reserve(numElements);
		}

		class RecyclingListIterator
		{
		public:
			RecyclingListIterator(RecyclingList& parent, int32 index)
				: m_Parent(parent)
				, m_Index(index)
			{
				while (m_Index < m_Parent.m_List.size() && std::get_if<TFreeIndexType>(&m_Parent.m_List[m_Index]) != nullptr)
				{
					++m_Index;
				}
			}

			T& operator*() const
			{
				return std::get<T>(m_Parent.m_List[m_Index]);
			}
			RecyclingListIterator& operator++()
			{
				++m_Index;
				while (m_Index < m_Parent.m_List.size())
				{
					const T* valuePtr = std::get_if<0>(&m_Parent.m_List[m_Index]);
					if (valuePtr)
						break;
					++m_Index;
				} 
				return *this;
			}

			bool operator==(const RecyclingListIterator& rhs) { return m_Index == rhs.m_Index; }
			bool operator!=(const RecyclingListIterator& rhs) { return !(*this == rhs); }

			RecyclingList& m_Parent;
			int32 m_Index = 0;
		};

		using iterator = RecyclingListIterator;
		iterator begin() { return iterator(*this, 0); }
		iterator end() { return iterator(*this, static_cast<int32>(m_List.size())); }

	private:
		TList m_List;
		TFreeIndexType m_FirstFreeIndex = s_InvalidIndex;
	};
}