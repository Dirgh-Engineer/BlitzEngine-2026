#pragma once

namespace BlitzEngine::Core::TimeUtil
{
	// seconds since the first call
	float GetTime();
	// seconds since the previous call to GetDeltaTime
	float GetDeltaTime();
}
