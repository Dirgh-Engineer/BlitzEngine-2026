#include "Precompiled.h"
#include "DebugUI.h"
#include "GraphicsSystem.h"

#include <ImGui/Inc/imgui_impl_dx11.h>
#include <ImGui/Inc/imgui_impl_win32.h>

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

namespace
{
	Core::WindowMessageHandler sMessageHandler;

	bool IsMouseMessage(UINT message)
	{
		return (message >= WM_LBUTTONDOWN && message <= WM_MBUTTONDBLCLK)
			|| message == WM_MOUSEWHEEL
			|| message == WM_MOUSEHWHEEL;
	}

	bool IsKeyboardMessage(UINT message)
	{
		return message == WM_KEYDOWN || message == WM_KEYUP || message == WM_SYSKEYDOWN || message == WM_SYSKEYUP || message == WM_CHAR;
	}

	// ImGui sees every message first. A click or key it wants for itself is not passed on,
	// so dragging a slider never moves the camera as well.
	LRESULT CALLBACK DebugUIMessageHandler(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
	{
		const ImGuiIO& io = ImGui::GetIO();
		const bool wanted = (io.WantCaptureMouse && IsMouseMessage(message)) || (io.WantCaptureKeyboard && IsKeyboardMessage(message));

		const LRESULT handled = ImGui_ImplWin32_WndProcHandler(window, message, wParam, lParam);
		if (wanted)
		{
			return handled;
		}
		if (handled != 0)
		{
			return handled;
		}
		return sMessageHandler.Forward(window, message, wParam, lParam);
	}
}

void DebugUI::StaticInitialize(HWND window, bool docking, bool multiViewport)
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGuiIO& io = ImGui::GetIO();
	io.IniFilename = nullptr;	// do not litter the working directory with a layout file
	if (docking)
	{
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	}
	if (multiViewport)
	{
		io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
	}

	ImGui_ImplWin32_Init(window);
	ImGui_ImplDX11_Init(GraphicsSystem::Get()->GetDevice(), GraphicsSystem::Get()->GetContext());

	sMessageHandler.Hook(window, DebugUIMessageHandler);
}

void DebugUI::StaticTerminate()
{
	sMessageHandler.Unhook();

	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

void DebugUI::SetTheme(Theme theme)
{
	switch (theme)
	{
	case Theme::Classic: ImGui::StyleColorsClassic(); break;
	case Theme::Dark: ImGui::StyleColorsDark(); break;
	case Theme::Light: ImGui::StyleColorsLight(); break;
	}
}

void DebugUI::BeginRender()
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

void DebugUI::EndRender()
{
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	{
		ImGui::UpdatePlatformWindows();
		ImGui::RenderPlatformWindowsDefault();
	}
}
