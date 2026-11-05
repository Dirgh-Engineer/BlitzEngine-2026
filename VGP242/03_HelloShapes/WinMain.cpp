#include <BlitzEngine/Inc/BlitzEngine.h>
#include "DoColorState.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    BlitzEngine::AppConfig config;
    config.appName = L"Hello Shapes";
    config.winWidth = 720;
    config.winHeight = 720;

    auto& app = BlitzEngine::MainApp();
    app.AddState<DoColorState>("DoColorState");
    app.Run(config);

    return 0;
}