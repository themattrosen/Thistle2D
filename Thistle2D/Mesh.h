#pragma once

#include "Definitions.h"

namespace th
{
	constexpr float s_QuadMeshVerts[] =
	{
		// vertexes,        uv coords
		 0.5f,  0.5f, 0.0f, 1.0f, 1.0f, // top right
		 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, // bottom right
		-0.5f, -0.5f, 0.0f, 0.0f, 0.0f, // bottom left
		-0.5f,  0.5f, 0.0f, 0.0f, 1.0f  // top left
	};

	constexpr uint32 s_QuadMeshIndices[] =
	{
		0, 1, 3,   // first triangle
		1, 2, 3    // second triangle
	};
}
