#pragma once

#include "AABB.h"
#include "Body.h"
#include "Circle.h"
#include "GraphicsContext.h"
#include "PhysicsWorld.h"
#include "RenderableObject.h"
#include "Shape.h"
#include <string>
#include <unordered_map>

namespace th
{
	class PhysicalObject : public RenderableObject
	{
	public:
		PhysicalObject(
			const std::string& name,
			const TTextureID& texture,
			const vec2& pos = vec2(),
			float mass = 1.f,
			const vec4& color = vec4(1.f))
			: RenderableObject(name, texture, pos, color)
			, m_Body(GetTransform(), mass)
		{
		}
		PhysicalObject(const PhysicalObject& rhs)
			: RenderableObject(rhs)
			, m_Body(rhs.m_Body)
			, m_DebugDraw(rhs.m_DebugDraw)
		{
			m_Body.m_Transform = GetTransform();
			for (auto&& [name, shape] : rhs.m_Shapes)
			{
				auto* newShape = shape->Clone();
				m_Shapes[name] = newShape;
				newShape->m_GameObject = this;
				newShape->m_Body = GetBody();
				newShape->m_Transform = GetTransform();
			}
		}
		IMPLEMENT_CLONE(PhysicalObject);

		void OnActivated() override
		{
			RenderableObject::OnActivated();
			for (auto&& [shapeName, shape] : m_Shapes)
			{
				PhysicsWorld::Instance().AddShape(shape);
			}
		}

		void OnDeactivated() override
		{
			for (auto&& [shapeName, shape] : m_Shapes)
			{
				PhysicsWorld::Instance().DestroyShape(shape);
			}
			RenderableObject::OnDeactivated();
		}

		void Exit() override
		{
			for (auto&& [shapeName, shape] : m_Shapes)
			{
				if (IsActive())
				{
					PhysicsWorld::Instance().DestroyShape(shape);
				}
				delete shape;
			}
			m_Shapes.clear();

			RenderableObject::Exit();
		}

		void Update(float dt) override
		{
			RenderableObject::Update(dt);
			m_Body.Update(dt);
			HandleDebugDraw();
		}

		void AddShape(const std::string& shapeName, Shape* newShape)
		{
			auto findIter = m_Shapes.find(shapeName);
			if (findIter == m_Shapes.end())
			{
				newShape->m_Body = &m_Body;
				newShape->m_Transform = GetTransform();
				newShape->m_GameObject = this;
				m_Shapes.insert_or_assign(shapeName, newShape);
				if (IsActive())
				{
					PhysicsWorld::Instance().AddShape(newShape);
				}
			}

			ASSERT(findIter == m_Shapes.end() && "attempting to add a shape with a non-unique name!");
		}

		Shape* ModifyShape(const std::string& shapeName)
		{
			auto findIter = m_Shapes.find(shapeName);
			if (findIter == m_Shapes.end())
				return nullptr;
			return findIter->second;
		}

		const Shape* GetShape(const std::string& shapeName) const
		{
			auto findIter = m_Shapes.find(shapeName);
			if (findIter == m_Shapes.end())
				return nullptr;
			return findIter->second;
		}

		void RemoveShape(const std::string& shapeName)
		{
			auto findIter = m_Shapes.find(shapeName);
			if (findIter != m_Shapes.end())
			{
				Shape* shape = findIter->second;
				if (IsActive())
				{
					PhysicsWorld::Instance().DestroyShape(shape);
				}

				delete shape;
				m_Shapes.erase(findIter);
			}
			ASSERT(findIter != m_Shapes.end() && "attempting to remove a shape with a name that doesn't exist!");
		}

		Body* GetBody() { return &m_Body; }
		
		void SetMass(float mass) { m_Body.SetMass(mass); }
		float GetMass() const { return m_Body.m_Mass; }
		float GetInvMass() const { return m_Body.m_InvMass; }

		void SetVelocity(const vec2& velocity) { m_Body.m_Velocity = velocity; }
		const vec2& GetVelocity() const { return m_Body.m_Velocity; }

		void SetIsStatic(bool isStatic) { m_Body.SetIsStatic(isStatic); }
		bool IsStatic() const { return m_Body.m_IsStatic; }

		void SetDebugDraw(bool draw) { m_DebugDraw = draw; }
		void HandleDebugDraw()
		{
			if (!m_DebugDraw)
				return;

			auto& context = th::GraphicsContext::Instance();
			for (const auto& [name, shape] : m_Shapes)
			{
				shape->DebugDraw(vec4(1.f, 0.f, 0.f, 1.f));
			}
		}
	private:
		th::Body m_Body;
		std::unordered_map<std::string, Shape*> m_Shapes;
		bool m_DebugDraw = false;
	};
}