#include <BlitzEngine/Inc/BlitzEngine.h>
#include "DebugState.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    BlitzEngine::AppConfig config;
    config.appName = L"Hello Debug - SimpleDraw";
    config.winWidth = 1160;
    config.winHeight = 720;
    auto& app = BlitzEngine::MainApp();
    app.AddState<DebugState>("DebugState");
    app.Run(config);
    return 0;
}
