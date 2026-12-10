#include "Precompiled.h"
#include "WindowMessageHandler.h"
#include "DebugUtil.h"

using namespace BlitzEngine::Core;

void WindowMessageHandler::Hook(HWND window, WNDPROC callback)
{
	mWindow = window;
	mPrevious = reinterpret_cast<WNDPROC>(GetWindowLongPtrW(window, GWLP_WNDPROC));
	SetWindowLongPtrW(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(callback));
}

void WindowMessageHandler::Unhook()
{
	if (mWindow != nullptr)
	{
		SetWindowLongPtrW(mWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(mPrevious));
	}
	mWindow = nullptr;
	mPrevious = nullptr;
}

LRESULT WindowMessageHandler::Forward(HWND window, UINT message, WPARAM wParam, LPARAM lParam) const
{
	ASSERT(mPrevious != nullptr, "WindowMessageHandler: nothing is hooked");
	return CallWindowProcW(mPrevious, window, message, wParam, lParam);
}
