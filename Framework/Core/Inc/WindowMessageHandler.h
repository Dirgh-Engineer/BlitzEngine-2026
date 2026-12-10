#pragma once

#include "Common.h"

namespace BlitzEngine::Core
{
	// Lets several systems listen to one window. Each system hooks in with its own
	// callback and forwards every message to whatever was installed before it.
	// Unhook in the reverse order of hooking.
	class WindowMessageHandler
	{
	public:
		void Hook(HWND window, WNDPROC callback);
		void Unhook();

		LRESULT Forward(HWND window, UINT message, WPARAM wParam, LPARAM lParam) const;

	private:
		HWND mWindow = nullptr;
		WNDPROC mPrevious = nullptr;
	};
}
