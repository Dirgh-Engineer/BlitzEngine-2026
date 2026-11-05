#include "Precompiled.h"
#include "BlitzEngine.h"

BlitzEngine::App& BlitzEngine::MainApp()
{
    static App app;
    return app;
}
