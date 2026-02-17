#pragma once
#include "EventManager.h"
#include "VariadicMacroHelper.h"

#include <initializer_list>
#include <functional>
#include <unordered_map>

namespace th
{
	class Observer
	{
	public:
		Observer(Subject* subject)
			: m_Subject(subject)
			, m_Next(nullptr)
			, m_Prev(nullptr)
		{}
		virtual ~Observer() = default;
		virtual void OnEvent(Event* e) = 0;
	protected:
		friend class Subject;
		Subject* m_Subject;
		Observer* m_Next;
		Observer* m_Prev;
	};

	template<typename T, typename... EventType>
	class EventListener : public Observer
	{
	public:
		EventListener(Subject* subject) : Observer(subject)
		{
			std::initializer_list<EventID> list = { EventType::GetEventID()... };

			static_assert(std::is_base_of<Observer, T>::value);

			subject->AddObserver(this, list);
			BindCallback<EventType...>(EventType{}...);
		}

		virtual ~EventListener()
		{
			m_Subject->RemoveObserver(this, { EventType::GetEventID()... });
			m_Callbacks.clear();
		}

		template<typename E>
		using EventCallback = void (T::*)(const E&);

		template<typename E, typename... Es>
		void BindCallback(E&& dummy, Es&&... others)
		{
			static_assert(std::is_base_of<Event, E>::value);
			T* thisPtr = reinterpret_cast<T*>(this);
			auto storedFunction = [&](Event* e)
			{
				EventCallback<E> callback = &T::OnEvent;
				(thisPtr->*callback)(*e->GetAs<E>());
			};
			m_Callbacks.insert_or_assign(E::GetEventID(), storedFunction);
			BindCallback<Es...>(std::move(others)...);
		}

		template<typename E>
		void BindCallback(E&& dummy)
		{
			static_assert(std::is_base_of<Event, E>::value);
			T* thisPtr = reinterpret_cast<T*>(this);
			auto storedFunction = [&](Event* e)
			{
				EventCallback<E> callback = &T::OnEvent;
				(thisPtr->*callback)(*e->GetAs<E>());
			};
			m_Callbacks.insert_or_assign(E::GetEventID(), storedFunction);
		}

		virtual void OnEvent(Event* e) override
		{
			auto iter = m_Callbacks.find(e->GetID());
			if (iter != m_Callbacks.end())
			{
				iter->second(e);
			}
		}

		std::unordered_map<EventID, std::function<void(Event*)>> m_Callbacks;
	};
}