#pragma once

#include "Context.h"
#include "EventListener.h"
#include "GameObjectCommon.h"
#include "PhysicsEvents.h"
#include "RecyclingList.h"
#include <string>
#include <unordered_map>

#include <iostream>

namespace th
{
	class GameObject;

	class GameObjectManager final
		: public ContextSingleton<GameObjectManager>
		, public EventListener<GameObjectManager, CollisionStartedEvent, CollisionEndedEvent>
	{
	public:
		void Init() override;
		void Exit() override;
		void Update(float dt) override;
		void LateUpdate() override;

		// external code allocates object, gameobject manager frees object.
		th::TObjectID AddObject(GameObject* object, bool activate = true);
		void DestroyObject(GameObject* object, bool deactivate = true);
		void DestroyObject(TObjectID id, bool deactivate = true) { DestroyObject(ModifyObject(id), deactivate); }

		GameObject* ModifyObject(TObjectID id);
		const GameObject* GetObject(TObjectID id);

		template<typename T>
		T* ModifyObjectAs(TObjectID id)
		{
			return dynamic_cast<T*>(ModifyObject(id));
		}

		template<typename T>
		const T* GetObjectAs(TObjectID id)
		{
			return dynamic_cast<const T*>(GetObject(id));
		}

		const TGameObjectSet* GetObjectsByName(const std::string& name) const;

		GameObjectManager();

		void OnEvent(const CollisionStartedEvent& startEvent);

		void OnEvent(const CollisionEndedEvent& endedEvent);
	private:
		RecyclingList<GameObject*> m_Objects;

		std::unordered_map<GameObject*, bool> m_DeleteList;

		std::unordered_map<std::string, TGameObjectSet> m_ObjectsByName;
	};
}