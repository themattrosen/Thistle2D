#include "FramerateManager.h"
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#define CUTE_TIME_IMPLEMENTATION
#include "External/cute_time.h"

float th::FrameRateManager::DT()
{
	return ct_time();
}
