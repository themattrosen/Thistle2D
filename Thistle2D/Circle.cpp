#include "Circle.h"
#include "AABB.h"
#include "GraphicsContext.h"

bool th::Circle::CollidesWith(const Shape* rhs, Manifold& manifold) const
{
	switch (rhs->m_Type)
	{
		using enum EShapeType;
	case None:
	case MAX:
		return false;
	case Circle:
	{
		// circle circle collision
		const th::Circle* other = dynamic_cast<const th::Circle*>(rhs);
		const vec2 pos1 = GetPosition();
		const vec2 pos2 = other->GetPosition();
		vec2 n = pos2 - pos1;

		const float r1 = m_Radius;
		const float r2 = other->m_Radius;
		float r = r1 + r2;
		r *= r;

		if (n.SquareLength() > r)
			return false;

		const float d = n.Length();

		if (d != 0.f)
		{
			manifold.m_Penetration = r - d;
			n.Normalize();
			manifold.m_Normal = n;
		}
		// circles on same position?
		else
		{
			manifold.m_Penetration = r1;
			manifold.m_Normal = vec2(1.f, 0.f);
		}

		return true;
	}
	case AABB:
	{
		// circle aabb collision
		const th::AABB* box = dynamic_cast<const th::AABB*>(rhs);
		const th::Circle* circle = this;

		const vec2 local = vec2(box->m_Width / 2.f, box->m_Height / 2.f);
		const vec2 min1 = GetPosition() - local;
		const vec2 max1 = GetPosition() + local;

		const vec2 n = circle->GetPosition() - box->GetPosition();
		vec2 closest = n;

		const float x_extent = (max1.x - min1.x) / 2.f;
		const float y_extent = (max1.y - min1.y) / 2.f;

		closest.x = CLAMP(-x_extent, x_extent, closest.x);
		closest.y = CLAMP(-y_extent, y_extent, closest.y);

		bool inside = false;

		if (th::NearlyEqual(n, closest))
		{
			inside = true;
			if (abs(n.x) > abs(n.y))
			{
				if (closest.x > 0.f)
					closest.x = x_extent;
				else
					closest.x = -x_extent;
			}
			else
			{
				if (closest.y > 0.f)
					closest.y = y_extent;
				else
					closest.y = -y_extent;
			}
		}

		const vec2 normal = n - closest;
		float d = normal.SquareLength();
		const float r = circle->m_Radius;

		if (d > r * r && !inside)
			return false;

		d = sqrt(d);

		if (inside)
		{
			manifold.m_Normal = n * -1.f;
			manifold.m_Penetration = r - d;
		}
		else
		{
			manifold.m_Normal = n;
			manifold.m_Penetration = r - d;
		}

		return true;
	}
	}

	return false;
}

void th::Circle::DebugDraw(const vec4& color) const
{
	GraphicsContext::Instance().DrawCircle(GetPosition(), m_Radius, color);
}
