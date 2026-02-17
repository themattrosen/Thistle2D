#include "AABB.h"
#include "Circle.h"
#include "GraphicsContext.h"

vec2 th::AABB::GetMin() const
{
	const vec2 local = vec2(m_Width / 2.f, m_Height / 2.f);
	return GetPosition() - local;
}

vec2 th::AABB::GetMax() const
{
	const vec2 local = vec2(m_Width / 2.f, m_Height / 2.f);
	return GetPosition() + local;
}

bool th::AABB::CollidesWith(const Shape* rhs, Manifold& manifold) const
{
	switch (rhs->m_Type)
	{
		using enum EShapeType;
	case None:
	case MAX:
		return false;
	case Circle:
	{
		// circle aabb collision
		const th::AABB* box = this;
		const th::Circle* circle = dynamic_cast<const th::Circle*>(rhs);

		const vec2 min1 = GetMin();
		const vec2 max1 = GetMax();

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
	case AABB:
	{
		// AABB AABB collision
		const th::AABB* other = dynamic_cast<const th::AABB*>(rhs);
		const vec2 min1 = GetMin();
		const vec2 max1 = GetMax();
		const vec2 min2 = other->GetMin();
		const vec2 max2 = other->GetMax();

		const vec2 pos1 = this->GetPosition();
		const vec2 pos2 = other->GetPosition();
		const vec2 n = pos1 - pos2;
		const float a_extent = (max1.x - min1.x) / 2.f;
		const float b_extent = (max2.x - min2.x) / 2.f;

		const float x_overlap = a_extent + b_extent - abs(n.x);

		// sat test on x axis
		if (x_overlap > 0)
		{
			// calculate half extents along x axis for each object
			const float a_extent = (max1.y - min1.y) / 2.f;
			const float b_extent = (max2.y - min2.y) / 2.f;
			const float y_overlap = a_extent + b_extent - abs(n.y);

			// sat test on y axis
			if (y_overlap > 0)
			{
				if (x_overlap < y_overlap)
				{
					if (n.x < 0)
						manifold.m_Normal = vec2(-1.f, 0.f);
					else
						manifold.m_Normal = vec2(1.f, 0.f);
					manifold.m_Penetration = x_overlap;
					return true;
				}
				else
				{
					if (n.y < 0)
						manifold.m_Normal = vec2(0.f, -1.f);
					else
						manifold.m_Normal = vec2(0.f, 1.f);
					manifold.m_Penetration = y_overlap;
					return true;
				}
			}
		}

	}
	}

	return false;
}

void th::AABB::DebugDraw(const vec4& color) const
{
	GraphicsContext::Instance().DrawAABB(GetPosition(), vec2(m_Width, m_Height), color);
}
