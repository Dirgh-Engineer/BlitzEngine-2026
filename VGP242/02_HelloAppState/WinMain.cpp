#include <BlitzEngine/Inc/BlitzEngine.h>
#include "MainState.h"
#include "GameState.h"

using namespace BlitzEngine;

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	AppConfig settings;
	settings.appName = L"Blitz 02 - Hello App State (Space = switch state)";

	App& engine = MainApp();
	engine.AddState<MainState>("MainState");	// the first state added is the one that starts
	engine.AddState<GameState>("GameState");
	engine.Run(settings);
	return 0;
}
