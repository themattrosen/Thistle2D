#pragma once

#include "Shape.h"

namespace th
{
	struct Circle final : public Shape
	{
		Circle(float radius, const vec2& localPos = vec2(), Body* body = nullptr)
			: Shape(EShapeType::Circle, localPos, body)
			, m_Radius(radius)
		{}
		IMPLEMENT_SHAPE_CLONE(Circle);

		float m_Radius;

		bool CollidesWith(const Shape* rhs, Manifold& manifold) const override;
		void DebugDraw(const vec4& color) const override;
	};
}