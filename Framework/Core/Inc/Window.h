#pragma once

#include "Common.h"

namespace BlitzEngine::Core
{
	class Window
	{
	public:
		// width and height describe the client area
		void Initialize(HINSTANCE instance, const std::wstring& title, uint32_t width, uint32_t height);
		void Terminate();

		void ProcessMessage();

		HWND GetWindowHandle() const { return mWindow; }
		bool IsActive() const { return mIsActive; }

	private:
		HINSTANCE mInstance = nullptr;
		HWND mWindow = nullptr;
		bool mIsActive = false;
	};
}
