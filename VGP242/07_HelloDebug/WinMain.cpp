#include "GameState.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	BlitzEngine::AppConfig settings;
	settings.appName = L"Blitz 07 - Hello Debug (ImGui panel, WASD/QE move, right mouse look)";

	BlitzEngine::App& engine = BlitzEngine::MainApp();
	engine.AddState<GameState>("GameState");
	engine.Run(settings);
	return 0;
}
