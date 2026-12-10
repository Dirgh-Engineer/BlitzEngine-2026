#pragma once

#include "Common.h"
#include "TimeUtil.h"

namespace BlitzEngine::Core
{
	namespace Detail
	{
		inline void Output(const char* prefix, const char* format, va_list args)
		{
			char message[512];
			vsnprintf(message, sizeof(message), format, args);

			char line[640];
			snprintf(line, sizeof(line), "(%.3f) %s%s\n", TimeUtil::GetTime(), prefix, message);
			OutputDebugStringA(line);
		}
	}

	// printf-style output to the debugger window, prefixed with the engine time
	inline void Log(const char* format, ...)
	{
		va_list args;
		va_start(args, format);
		Detail::Output("", format, args);
		va_end(args);
	}

	inline void LogAssertFailure(const char* file, int line, const char* format, ...)
	{
		char prefix[320];
		snprintf(prefix, sizeof(prefix), "[ASSERT] %s(%d): ", file, line);

		va_list args;
		va_start(args, format);
		Detail::Output(prefix, format, args);
		va_end(args);
	}
}

#if defined(_DEBUG)

#define LOG(...) ::BlitzEngine::Core::Log(__VA_ARGS__)

#define ASSERT(condition, ...)                                                                   \
	do                                                                                           \
	{                                                                                            \
		if (!(condition))                                                                        \
		{                                                                                        \
			::BlitzEngine::Core::LogAssertFailure(__FILE__, __LINE__, __VA_ARGS__);              \
			DebugBreak();                                                                        \
		}                                                                                        \
	} while (false)

#else

#define LOG(...) ((void)0)
#define ASSERT(condition, ...) ((void)sizeof(condition))

#endif
