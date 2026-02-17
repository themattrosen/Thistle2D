#include "EventManager.h"
#include "EventListener.h"

void th::Subject::AddObserver(Observer* observer, const std::initializer_list<EventID>& ids)
{
	for (const EventID& id : ids)
	{
		auto iter = m_Observers.find(id);
		if (iter == m_Observers.end())
		{
			m_Observers.insert_or_assign(id, observer);
		}
		else
		{
			// insert front of linked list
			Observer* currFront = iter->second;
			currFront->m_Prev = observer;
			observer->m_Next = currFront;
			iter->second = observer;
		}
	}
}

void th::Subject::RemoveObserver(Observer* observer, const std::initializer_list<EventID>& ids)
{
	for (const EventID& id : ids)
	{
		auto iter = m_Observers.find(id);
		if (iter != m_Observers.end())
		{
			Observer* currFront = iter->second;
			if (currFront == observer)
			{
				if (currFront->m_Next)
					currFront->m_Next->m_Prev = nullptr;
				iter->second = currFront->m_Next;
				observer->m_Next = nullptr;
			}
			else
			{
				if (observer->m_Prev)
					observer->m_Prev->m_Next = observer->m_Next;

				if (observer->m_Next)
					observer->m_Next->m_Prev = observer->m_Prev;

				observer->m_Next = nullptr;
				observer->m_Prev = nullptr;
			}
		}
	}
}


void th::Subject::SendEvent(Event* ev)
{
	auto iter = m_Observers.find(ev->GetID());
	if (iter != m_Observers.end())
	{
		Observer* looper = iter->second;
		while (looper != nullptr)
		{
			looper->OnEvent(ev);
			looper = looper->m_Next;
		}
	}
}

void th::Subject::QueueEvent(Event* ev)
{
	Event* clone = ev->Clone();
	m_EventQueue.push_back(clone);
}

void th::Subject::Update()
{
	for (Event* next : m_EventQueue)
	{
		SendEvent(next);
		delete(next);
	}

	m_EventQueue.clear();
}

void th::EventManager::Init()
{
}

void th::EventManager::Exit()
{
}

void th::EventManager::Update(float dt)
{
	(void)dt;
	Subject::Update();
}
