#pragma once
#include "Event.h"
#include "Context.h"

#include <unordered_map>
#include <initializer_list>

namespace th
{
	class Subject
	{
	public:
		Subject() = default;
		virtual ~Subject() = default;

		virtual void AddObserver(class Observer* observer, const std::initializer_list<EventID>& ids);
		virtual void RemoveObserver(class Observer* observer, const std::initializer_list<EventID>& ids);

		void SendEvent(Event* ev);

		void QueueEvent(Event* ev);

		void Update();

	private:
		std::unordered_map<EventID, Observer*> m_Observers;
		std::vector<Event*> m_EventQueue;
	};

	class EventManager final 
		: public Subject
		, public ContextSingleton<EventManager>
	{
	public:
		void Init() override;
		void Exit() override;
		void Update(float dt) override;
	};
}