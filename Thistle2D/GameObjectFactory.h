#pragma once

#include "Context.h"

#include <string>
#include <type_traits>
#include <unordered_map>

namespace th
{
	class GameObject;

	class GameObjectFactory final : public ContextSingleton<GameObjectFactory>
	{
	public:
		void Init() override;
		void Exit() override;

		// adding an archetype transfers pointer ownership to the factory
		void AddArchetype(const std::string& archetypeName, GameObject* archetype);
		GameObject* ModifyArchetype(const std::string& archetypeName) const;
		const GameObject* GetArchetype(const std::string& archetypeName) const;
		void ClearArchetypes();

		GameObject* Create(const std::string& archetypeName, const std::string& objectName) const;

		template<typename T, class = std::enable_if<std::is_base_of_v<GameObject, T>, void>>
		T* CreateAs(const std::string& archetypeName, const std::string& objectName) const
		{
			return dynamic_cast<T*>(Create(archetypeName, objectName));
		}

	private:
		std::unordered_map<std::string, GameObject*> m_Archetypes;
	};
}