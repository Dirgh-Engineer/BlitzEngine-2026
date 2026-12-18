#include "GameState.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	BlitzEngine::AppConfig settings;
	settings.appName = L"Blitz 08 - Solar System (WASD/QE move, hold right mouse to look)";

	BlitzEngine::App& engine = BlitzEngine::MainApp();
	engine.AddState<GameState>("GameState");
	engine.Run(settings);
	return 0;
}
