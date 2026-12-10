#pragma once

#include "Common.h"

#include <ImGui/Inc/imgui.h>

namespace BlitzEngine::Graphics::DebugUI
{
	enum class Theme
	{
		Classic,
		Dark,
		Light
	};

	void StaticInitialize(HWND window, bool docking = false, bool multiViewport = false);
	void StaticTerminate();
	void SetTheme(Theme theme);

	// wrap all ImGui calls of one frame between these two
	void BeginRender();
	void EndRender();
}
