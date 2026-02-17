#pragma once

// OS defines
#ifdef _WIN32
#	define TH_WINDOWS
#else
#	error Thistle2D only supports Windows!
#endif

// assertions
#include <cassert>
//#ifdef _DEBUG
#	define ASSERT(cond) \
		if((cond)) {} else { __debugbreak(); }
//#else
//#	define ASSERT(cond) 
//#endif
#define STATIC_ASSERT(cond, ...) static_assert(cond, __VA_ARGS__) 

// alignment
#define TH_ALIGN(num_bytes) __declspec(align( (num_bytes) ))

// type defs
using int8 = signed char;
using uint8 = unsigned char;
using int16 = signed short;
using uint16 = unsigned short;
using int32 = signed int;
using uint32 = unsigned int;
using int64 = __int64;
using uint64 = unsigned __int64;

// bit stuff
#define BIT(num) (1 << num)