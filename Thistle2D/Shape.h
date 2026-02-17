#pragma once

#include "Body.h"
#include "Manifold.h"
#include "PhysicsCommon.h"
#include "Transform.h"
#include "Vec2.h"

namespace th
{
	class GameObject;

	struct Shape
	{
		Shape(EShapeType type, const vec2& localPos = vec2(), Body* body = nullptr)
			: m_Type(type)
			, m_Body(body)
			, m_Transform(nullptr)
			, m_LocalPosition(localPos)
		{
			if (m_Body)
			{
				m_Transform = m_Body->m_Transform;
			}
		}
		Body* m_Body;
		Transform* m_Transform;
		GameObject* m_GameObject;
		vec2 m_LocalPosition;
		TShapeID m_ID = s_InvalidShapeID;
		uint32 m_Group = 0;
		uint32 m_CollidesWith = 0;
		EShapeType m_Type;
		bool m_JustCollided = false;
		bool m_IsTrigger = false;

		vec2 GetPosition() const
		{
			if (m_Transform)
				return m_Transform->GetPosition() + m_LocalPosition;
			else
				return m_LocalPosition;
		}

		void SetPosition(const vec2& pos)
		{
			if (m_Transform)
			{
				const vec2& newTranslate = pos - m_LocalPosition;
				m_Transform->SetPosition(newTranslate);
			}
			else
			{
				m_LocalPosition = pos;
			}
		}

		void AddGroup(EPhysicsGroup group) { m_Group |= group; }
		void AddMask(EPhysicsGroup mask) { m_CollidesWith |= mask; }
		void RemoveGroup(EPhysicsGroup group) { m_Group &= ~group; }
		void RemoveMask(EPhysicsGroup mask) { m_CollidesWith &= ~mask; }
		bool HasGroup(EPhysicsGroup group) const { return m_Group & group; }
		bool HasMask(EPhysicsGroup mask) const { return m_CollidesWith & mask; }
		bool CanCollideWith(uint32 otherGroup) const { return m_CollidesWith & otherGroup; }

		virtual bool CollidesWith(const Shape* rhs, Manifold& manifold) const = 0;
		virtual void DebugDraw(const vec4& color) const = 0;
		virtual Shape* Clone() const = 0;

		template<typename T>
		T* GetAs()
		{
			return dynamic_cast<T*>(this);
		}
	};
#define IMPLEMENT_SHAPE_CLONE(ClassName) Shape* Clone() const override { return new ClassName(*this); }

}