#include "Precompiled.h"
#include "Window.h"
#include "DebugUtil.h"

using namespace BlitzEngine::Core;

namespace
{
	constexpr const wchar_t* kWindowClassName = L"BlitzEngineWindowClass";

	LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
	{
		if (message == WM_DESTROY)
		{
			PostQuitMessage(0);
			return 0;
		}
		return DefWindowProcW(window, message, wParam, lParam);
	}
}

void Window::Initialize(HINSTANCE instance, const std::wstring& title, uint32_t width, uint32_t height)
{
	mInstance = instance;

	WNDCLASSEXW windowClass{};
	windowClass.cbSize = sizeof(windowClass);
	windowClass.style = CS_HREDRAW | CS_VREDRAW;
	windowClass.lpfnWndProc = WindowProc;
	windowClass.hInstance = instance;
	windowClass.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
	windowClass.hIconSm = LoadIconW(nullptr, IDI_APPLICATION);
	windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
	windowClass.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
	windowClass.lpszClassName = kWindowClassName;
	RegisterClassExW(&windowClass);

	// convert the requested client size into an outer window size
	RECT frame{ 0, 0, static_cast<LONG>(width), static_cast<LONG>(height) };
	AdjustWindowRect(&frame, WS_OVERLAPPEDWINDOW, FALSE);

	// never larger than the desktop, and centered on it
	RECT desktop{};
	SystemParametersInfoW(SPI_GETWORKAREA, 0, &desktop, 0);
	const int outerWidth = std::min<int>(frame.right - frame.left, desktop.right - desktop.left);
	const int outerHeight = std::min<int>(frame.bottom - frame.top, desktop.bottom - desktop.top);
	const int left = desktop.left + ((desktop.right - desktop.left) - outerWidth) / 2;
	const int top = desktop.top + ((desktop.bottom - desktop.top) - outerHeight) / 2;

	mWindow = CreateWindowExW(
		0, kWindowClassName, title.c_str(), WS_OVERLAPPEDWINDOW,
		left, top, outerWidth, outerHeight,
		nullptr, nullptr, instance, nullptr);
	ASSERT(mWindow != nullptr, "Window: failed to create window");

	ShowWindow(mWindow, SW_SHOWNORMAL);
	UpdateWindow(mWindow);
	mIsActive = (mWindow != nullptr);
}

void Window::Terminate()
{
	if (mWindow != nullptr)
	{
		DestroyWindow(mWindow);
		mWindow = nullptr;
	}
	UnregisterClassW(kWindowClassName, mInstance);
	mInstance = nullptr;
	mIsActive = false;
}

void Window::ProcessMessage()
{
	MSG message{};
	while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
	{
		if (message.message == WM_QUIT)
		{
			mIsActive = false;
		}
		TranslateMessage(&message);
		DispatchMessageW(&message);
	}
}
