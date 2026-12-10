#include "DoColorState.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	BlitzEngine::AppConfig settings;
	settings.appName = L"Blitz 04 - Hello Cube (WASD/QE move, hold right mouse to look)";

	BlitzEngine::App& engine = BlitzEngine::MainApp();
	engine.AddState<DoColorState>("DoColorState");
	engine.Run(settings);
	return 0;
}
