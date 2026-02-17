#pragma once

#include "Event.h"

namespace th
{
	struct Shape;
	class GameObject;

	EVENT_TYPE(CollisionStartedEvent, GameObject* m_ObjA = nullptr, const Shape* m_A = nullptr, GameObject* m_ObjB = nullptr, const Shape* m_B = nullptr);
	EVENT_TYPE(CollisionEndedEvent, GameObject* m_ObjA = nullptr, const Shape* m_A = nullptr, GameObject* m_ObjB = nullptr, const Shape* m_B = nullptr);
}