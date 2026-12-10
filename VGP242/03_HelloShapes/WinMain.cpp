#include <BlitzEngine/Inc/BlitzEngine.h>
#include "DoColorState.h"
#include "DoSomethingState.h"
#include "HeartState.h"

using namespace BlitzEngine;

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	AppConfig settings;
	settings.appName = L"Blitz 03 - Hello Shapes (Space = next shape)";
	settings.winWidth = 720;	// square window, so nothing is skewed
	settings.winHeight = 720;

	App& engine = MainApp();
	engine.AddState<DoColorState>("DoColorState");
	engine.AddState<DoSomethingState>("DoSomethingState");
	engine.AddState<HeartState>("HeartState");
	engine.Run(settings);
	return 0;
}
