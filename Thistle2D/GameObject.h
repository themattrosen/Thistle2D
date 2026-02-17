#pragma once

#include "Definitions.h"
#include "GameObjectCommon.h"
#include <string>

namespace th
{
	struct Shape;

	class GameObject
	{
	public:
		GameObject(const std::string& name)
			: m_Name(name)
		{}
		virtual ~GameObject() = default;

		// on spawn
		virtual void Init() {}
		// on destroy
		virtual void Exit() {}
		virtual void Update(float) {}
		virtual void LateUpdate() {}
		virtual void Draw() {}
		virtual void OnActivated() {}
		virtual void OnDeactivated() {}
		virtual GameObject* Clone() const { return new GameObject(*this); }
		virtual void OnCollisionStart(GameObject* obj, const Shape* otherShape, const Shape* myShape) {}
		virtual void OnCollisionEnded(GameObject* obj, const Shape* otherShape, const Shape* myShape) {}

		const std::string& GetName() const { return m_Name; }
		bool IsActive() const { return m_IsActive; }

		void SetIsActive(bool active)
		{
			if (active && !m_IsActive)
			{
				OnActivated();
			}
			else if (!active && m_IsActive)
			{
				OnDeactivated();
			}
		
			m_IsActive = active;
		}

		void AddTag(ETag tag)
		{
			m_Tags |= (int32)tag;
		}

		void RemoveTag(ETag tag)
		{
			m_Tags &= ~tag;
		}

		bool HasTag(ETag tag)
		{
			return m_Tags & tag;
		}

		TObjectID GetID() const { return m_ID; }
		void __SetID(TObjectID id) { m_ID = id; }
		void __SetName(const std::string& name) { m_Name = name; }

		template<typename T>
		const T* GetAs() const
		{
			return dynamic_cast<const T*>(this);
		}

		template<typename T>
		T* ModifyAs()
		{
			return dynamic_cast<T*>(this);
		}

	private:
		TObjectID m_ID = 0;
		std::string m_Name;
		int32 m_Tags = 0;
		bool m_IsActive = false;
	};

#define IMPLEMENT_CLONE(ClassName) GameObject* Clone() const override { return new ClassName(*this); }
}