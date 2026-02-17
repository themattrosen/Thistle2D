#pragma once

#include "RenderableObject.h"
#include "PhysicsWorld.h"
#include "Shape.h"

namespace th
{
	class TriggerObject : public RenderableObject
	{
	public:
		TriggerObject(const std::string& name, const TTextureID& texture, Shape* shape, const vec2& pos = vec2())
			: RenderableObject(name, texture, pos)
			, m_Shape(shape)
		{
			m_Shape->m_IsTrigger = true;
			m_Shape->m_Transform = GetTransform();
			m_Shape->m_GameObject = this;
		}
		TriggerObject(const TriggerObject& rhs)
			: RenderableObject(rhs)
			, m_Shape(nullptr)
		{
			if (rhs.m_Shape)
			{
				m_Shape = rhs.m_Shape->Clone();
				m_Shape->m_GameObject = this;
				m_Shape->m_Body = nullptr;
				m_Shape->m_Transform = GetTransform();
			}
		}
		IMPLEMENT_CLONE(TriggerObject);

		const Shape* GetShape() const { return m_Shape; }
		Shape* ModifyShape() { return m_Shape; }
		void SetLocalPosition(const vec2& localPos) { m_Shape->m_LocalPosition = localPos; }
		const vec2& GetLocalPosition() const { return m_Shape->m_LocalPosition; }

		void OnActivated() override
		{
			RenderableObject::OnActivated();
			PhysicsWorld::Instance().AddShape(m_Shape);
		}

		void OnDeactivated() override
		{
			PhysicsWorld::Instance().DestroyShape(m_Shape);
			RenderableObject::OnDeactivated();
		}
	protected:
		Shape* m_Shape;
	};
}