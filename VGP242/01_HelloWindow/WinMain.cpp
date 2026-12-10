#include <BlitzEngine/Inc/BlitzEngine.h>

using namespace BlitzEngine;

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	AppConfig settings;
	settings.appName = L"Blitz 01 - Hello Window";
	settings.winWidth = 1200;
	settings.winHeight = 720;

	App engine;
	engine.Run(settings);
	return 0;
}
