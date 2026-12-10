#include "DoColorState.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	BlitzEngine::AppConfig settings;
	settings.appName = L"Blitz 06 - Hello Textures (Space = next object, WASD/QE move, right mouse look)";

	BlitzEngine::App& engine = BlitzEngine::MainApp();
	engine.AddState<DoColorState>("DoColorState");
	engine.Run(settings);
	return 0;
}
