#include "Precompiled.h"
#include "TimeUtil.h"
#include "Common.h"

using Clock = std::chrono::steady_clock;

float BlitzEngine::Core::TimeUtil::GetTime()
{
	static const Clock::time_point start = Clock::now();
	return std::chrono::duration<float>(Clock::now() - start).count();
}

float BlitzEngine::Core::TimeUtil::GetDeltaTime()
{
	static Clock::time_point last = Clock::now();
	const Clock::time_point now = Clock::now();
	const float delta = std::chrono::duration<float>(now - last).count();
	last = now;
	return delta;
}
