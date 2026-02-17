#include "GameObjectFactory.h"

#include "GameObject.h"

void th::GameObjectFactory::Init()
{
}

void th::GameObjectFactory::Exit()
{
	ClearArchetypes();
}

void th::GameObjectFactory::AddArchetype(const std::string& archetypeName, GameObject* archetype)
{
	auto findIter = m_Archetypes.find(archetypeName);
	ASSERT(findIter == m_Archetypes.end());
	if (findIter != m_Archetypes.end())
		return;
	
	m_Archetypes.insert_or_assign(archetypeName, archetype);
}

th::GameObject* th::GameObjectFactory::ModifyArchetype(const std::string& archetypeName) const
{
	auto findIter = m_Archetypes.find(archetypeName);
	ASSERT(findIter != m_Archetypes.end());
	if (findIter != m_Archetypes.end())
		return findIter->second;
	return nullptr;
}

const th::GameObject* th::GameObjectFactory::GetArchetype(const std::string& archetypeName) const
{
	auto findIter = m_Archetypes.find(archetypeName);
	ASSERT(findIter != m_Archetypes.end());
	if (findIter != m_Archetypes.end())
		return findIter->second;
	return nullptr;
}

void th::GameObjectFactory::ClearArchetypes()
{
	for (auto&& [name, archetype] : m_Archetypes)
	{
		delete archetype;
	}
	m_Archetypes.clear();
}

th::GameObject* th::GameObjectFactory::Create(const std::string& archetypeName, const std::string& objectName) const
{
	auto* archetype = ModifyArchetype(archetypeName);
	if (!archetype)
		return nullptr;

	auto* newObject = archetype->Clone();
	newObject->__SetName(objectName);
	return newObject;
}
