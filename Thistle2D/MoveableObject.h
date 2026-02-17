#pragma once
#include "GameObject.h"
#include "Transform.h"

namespace th
{
	class MoveableObject : public th::GameObject
	{
	public:
		MoveableObject(const std::string& name, const vec2& pos = vec2())
			: GameObject(name)
			, m_Transform(pos)
		{}
		IMPLEMENT_CLONE(MoveableObject);

		Transform* GetTransform() { return &m_Transform; }
		const vec2& GetPosition() const { return m_Transform.GetPosition(); }
		const vec2& GetScale() const { return m_Transform.GetScale(); }
		float GetRotation() const { return m_Transform.GetRotation(); }

		virtual void SetPosition(const vec2& val) { m_Transform.SetPosition(val); }
		virtual void SetScale(const vec2& val) { m_Transform.SetScale(val); }
		virtual void SetRotation(const float& val) { m_Transform.SetRotation(val); }

	private:
		Transform m_Transform;
	};
}