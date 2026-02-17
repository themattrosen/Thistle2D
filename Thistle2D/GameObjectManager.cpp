#include "GameObjectManager.h"

#include "EventManager.h"
#include "GameObject.h"
#include "GameObjectCommon.h"

void th::GameObjectManager::Init()
{
	m_Objects.Reserve(s_ExpectedMaxGameObjects);
}

void th::GameObjectManager::Exit()
{
	for (auto* gameObject : m_Objects)
	{
		gameObject->SetIsActive(false);
		gameObject->Exit();
		delete gameObject;
	}
	m_Objects.Clear();
}

void th::GameObjectManager::Update(float dt)
{
	for (auto& [deletedObject, deactivate] : m_DeleteList)
	{
		if (deactivate)
		{
			deletedObject->SetIsActive(false);
		}
		deletedObject->Exit();
		m_Objects.Recycle(deletedObject->GetID());
		delete deletedObject;
	}
	m_DeleteList.clear();

	for (auto* gameObject : m_Objects)
	{
		if(gameObject->IsActive())
			gameObject->Update(dt);
	}
}

void th::GameObjectManager::LateUpdate()
{
	for (auto* gameObject : m_Objects)
	{
		if (gameObject->IsActive())
			gameObject->LateUpdate();
	}

	for (auto* gameObject : m_Objects)
	{
		if (gameObject->IsActive())
			gameObject->Draw();
	}
}

th::TObjectID th::GameObjectManager::AddObject(GameObject* object, bool activate)
{
	TObjectID newID;
	auto* newObject = m_Objects.Create(std::move(object), newID);
	newObject->__SetID(newID);

	newObject->Init();
	if (activate)
	{
		newObject->SetIsActive(true);
	}

	// add to name tracking by name
	auto nameFindIter = m_ObjectsByName.find(object->GetName());
	if (nameFindIter == m_ObjectsByName.end())
	{
		TGameObjectSet newSet;
		newSet.insert(object);
		m_ObjectsByName.insert_or_assign(object->GetName(), std::move(newSet));
	}
	else
	{
		nameFindIter->second.insert(object);
	}

	return newID;
}

void th::GameObjectManager::DestroyObject(GameObject* object, bool deactivate)
{
	if (!object)
		return;

	// remove from tracking by name
	auto nameFindIter = m_ObjectsByName.find(object->GetName());
	if (nameFindIter != m_ObjectsByName.end())
	{
		auto& objectSet = nameFindIter->second;
		objectSet.erase(object);
		if (objectSet.size() == 0)
		{
			m_ObjectsByName.erase(nameFindIter);
		}
	}

	m_DeleteList.insert_or_assign(object, deactivate);
}

th::GameObject* th::GameObjectManager::ModifyObject(TObjectID id)
{
	return m_Objects.Get(id);
}

const th::GameObject* th::GameObjectManager::GetObject(TObjectID id)
{
	return m_Objects.Get(id);
}

const th::TGameObjectSet* th::GameObjectManager::GetObjectsByName(const std::string& name) const
{
	const th::TGameObjectSet* result = nullptr;

	auto findIter = m_ObjectsByName.find(name);
	if (findIter != m_ObjectsByName.end())
		result = &findIter->second;

	return result;
}

th::GameObjectManager::GameObjectManager()
	: EventListener(&EventManager::Instance())
{
}

void th::GameObjectManager::OnEvent(const CollisionStartedEvent& startEvent)
{
	startEvent.m_ObjA->OnCollisionStart(startEvent.m_ObjB, startEvent.m_B, startEvent.m_A);
	startEvent.m_ObjB->OnCollisionStart(startEvent.m_ObjA, startEvent.m_A, startEvent.m_B);
}

void th::GameObjectManager::OnEvent(const CollisionEndedEvent& endedEvent)
{
	endedEvent.m_ObjA->OnCollisionEnded(endedEvent.m_ObjB, endedEvent.m_B, endedEvent.m_A);
	endedEvent.m_ObjB->OnCollisionEnded(endedEvent.m_ObjA, endedEvent.m_A, endedEvent.m_B);
}
