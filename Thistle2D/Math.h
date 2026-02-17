#pragma once

#include "Definitions.h"
#include "Matrix.h"
#include "External/glm/matrix.hpp"
#include "External/glm/gtc/matrix_transform.hpp"
#include <cmath>

#define M_PI 3.141593f
#define EPSILON 0.00001f

#define DEG_TO_RAD(deg) deg * M_PI / 180.0f
#define RAD_TO_DEG(rad) rad * 180.0f / M_PI

#define LERP_FLOAT(start, end, factor) ((start * (1.0f - factor)) + (end * factor))



#define LERP_VEC4(start, end, factor) (th::vec4(LERP_FLOAT((start).x, (end).x, factor), \
											LERP_FLOAT((start).y, (end).y, factor), \
											LERP_FLOAT((start).z, (end).z, factor), \
                                            LERP_FLOAT((start).w, (end).w, factor)))

#define CLAMP(low, high, val) ( (val > high) ? high : (val < low) ? low : val )
#define MAX(a, b) ( (a) > (b) ? (a) : (b) )

#define RAND_BETWEEN(min, max) (std::rand() % (max - min + 1) + min)
#define RAND_FLOAT(LO, HI) (LO + static_cast<float>(std::rand()) / (static_cast<float>(RAND_MAX / (HI - LO))))

#define TH_TRANSLATION_MATRIX(mat, vec) glm::translate(mat, vec)
#define TH_TRANSLATION_MATRIX_2D(mat, vec2D) TH_TRANSLATION_MATRIX(mat, th::vec3(vec2D.x, vec2D.y, 0.0f))

#define TH_ROTATION_MATRIX_X(mat, deg) glm::rotate(mat, DEG_TO_RAD(deg), th::vec3(1.0f, 0.0f, 0.0f))
#define TH_ROTATION_MATRIX_Y(mat, deg) glm::rotate(mat, DEG_TO_RAD(deg), th::vec3(0.0f, 1.0f, 0.0f))
#define TH_ROTATION_MATRIX_Z(mat, deg) glm::rotate(mat, DEG_TO_RAD(deg), th::vec3(0.0f, 0.0f, 1.0f))
#define TH_ROTATION_MATRIX_AXIS(mat, deg, axis) glm::rotate(mat, DEG_TO_RAD(deg), axis)

#define TH_ROTATION_MATRIX_2D(mat, deg) TH_ROTATION_MATRIX_Z(mat, deg)

#define TH_SCALE_MATRIX(mat, scale) glm::scale(mat, scale)
#define TH_SCALE_MATRIX_2D(mat, vec2D) TH_SCALE_MATRIX(mat, vec3(vec2D.x, vec2D.y, 1.0f))

#define TH_ORTHOG_MATRIX(left, right, bottom, top, zNear, zFar) glm::ortho(left, right, bottom, top, zNear, zFar)

#define TH_PERSPECTIVE_MATRIX(fovDeg, winWidth, winHeight, zNear, zFar) glm::perspective(DEG_TO_RAD(fovDeg), float(winWidth) / float(winHeight), zNear, zFar)

namespace th
{
	inline bool NearlyEqual(float lhs, float rhs, float epsilon = EPSILON)
	{
		return std::abs(lhs - rhs) <= epsilon;
	}

	template<typename T>
	constexpr T Sqr(T val)
	{
		return val * val;
	}

	constexpr float Sign(float val)
	{
		return val >= 0.f ? 1.f : -1.f;
	}
}