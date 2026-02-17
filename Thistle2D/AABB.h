#pragma once

#include "Shape.h"

namespace th
{
	struct AABB final : public th::Shape
	{
		AABB(float width, float height, const vec2& localPos = vec2(), Body* body = nullptr)
			: Shape(EShapeType::AABB, localPos, body)
			, m_Width(width)
			, m_Height(height)
		{}
		IMPLEMENT_SHAPE_CLONE(AABB);

		float m_Width, m_Height;

		vec2 GetMin() const;
		vec2 GetMax() const;

		bool CollidesWith(const Shape* rhs, Manifold& manifold) const override;
		void DebugDraw(const vec4& color) const override;
	};
}