#include "DoColorState.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	BlitzEngine::AppConfig settings;
	settings.appName = L"Blitz 05 - Hello MeshBuilder (Space = next shape)";

	BlitzEngine::App& engine = BlitzEngine::MainApp();
	engine.AddState<DoColorState>("DoColorState");
	engine.Run(settings);
	return 0;
}
