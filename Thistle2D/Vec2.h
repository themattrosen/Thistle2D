#pragma once

#include "Definitions.h"
#include "Math.h"
#include <cmath>

struct vec2
{
	union
	{
		struct
		{
			float x, y;
		};
		float m[2];
	};

	__forceinline constexpr vec2(float _x = 0.f, float _y = 0.f) : x(_x), y(_y) {}
	__forceinline vec2(const vec2& rhs) : x(rhs.x), y(rhs.y) {}
	__forceinline vec2& operator=(const vec2& rhs)
	{
		if (this != &rhs)
		{
			x = rhs.x;
			y = rhs.y;
		}
		return *this;
	}

	__forceinline vec2& operator+=(const vec2& rhs)
	{
		x += rhs.x;
		y += rhs.y;
		return *this;
	}

	__forceinline vec2 operator+(const vec2& rhs) const
	{
		vec2 lhs(*this);
		lhs += rhs;
		return lhs;
	}

	__forceinline vec2& operator-=(const vec2& rhs)
	{
		x -= rhs.x;
		y -= rhs.y;
		return *this;
	}

	__forceinline vec2 operator-(const vec2& rhs) const
	{
		vec2 lhs(*this);
		lhs -= rhs;
		return lhs;
	}

	__forceinline vec2& operator*=(const float& rhs)
	{
		x *= rhs;
		y *= rhs;
		return *this;
	}

	__forceinline vec2 operator*(const float& rhs) const
	{
		vec2 lhs(*this);
		lhs *= rhs;
		return lhs;
	}

	__forceinline bool operator==(const vec2& rhs) const
	{
		return (th::NearlyEqual(x, rhs.x) && th::NearlyEqual(y, rhs.y));
	}

	__forceinline bool operator!=(const vec2& rhs) const
	{
		return !(*this == rhs);
	}

	__forceinline static float Dot(const vec2& lhs, const vec2& rhs)
	{
		return lhs.x * rhs.x + lhs.y * rhs.y;
	}

	__forceinline float Dot(const vec2& rhs) const
	{
		return Dot(*this, rhs);
	}

	__forceinline static float Cross(const vec2& lhs, const vec2& rhs)
	{
		return lhs.x * rhs.y - lhs.y * rhs.x;
	}

	__forceinline static vec2 Cross(const vec2& lhs, float rhs)
	{
		return vec2(rhs * lhs.y, -rhs * lhs.x);
	}

	__forceinline static vec2 Cross(float lhs, const vec2& rhs)
	{
		return vec2(-lhs * rhs.y, lhs * rhs.x);
	}

	__forceinline float SquareLength() const
	{
		return Dot(*this);
	}

	__forceinline float Length() const
	{
		return std::sqrt(SquareLength());
	}

	__forceinline vec2& Normalize()
	{
		const float length = Length();
		if (th::NearlyEqual(length, 0.f))
			return *this;

		*this *= (1.f / length);
		return *this;
	}

	__forceinline vec2 Normalized() const
	{
		vec2 lhs(*this);
		return lhs.Normalize();
	}
};

namespace th
{
	inline bool NearlyEqual(const vec2& lhs, const vec2& rhs, float epsilon = EPSILON)
	{
		return (th::NearlyEqual(lhs.x, rhs.x, epsilon) && th::NearlyEqual(lhs.y, rhs.y, epsilon));
	}
}

#define LERP_VEC2(start, end, factor) (vec2(LERP_FLOAT((start).x, (end).x, factor), \
                                            LERP_FLOAT((start).y, (end).y, factor)))