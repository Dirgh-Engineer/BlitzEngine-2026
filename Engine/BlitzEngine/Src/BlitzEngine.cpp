#include "Precompiled.h"
#include "BlitzEngine.h"

BlitzEngine::App& BlitzEngine::MainApp()
{
	static App sApp;
	return sApp;
}
