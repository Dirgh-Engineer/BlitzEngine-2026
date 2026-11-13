#include <BlitzEngine/Inc/BlitzEngine.h>
#include "CubeState.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    BlitzEngine::AppConfig config;
    config.appName = L"HelloCube - WASD/Arrows Orbit, Q/E Zoom, R Reset";
    config.winWidth = 960;
    config.winHeight = 720;
    auto& app = BlitzEngine::MainApp();
    app.AddState<CubeState>("CubeState");
    app.Run(config);
    return 0;
}
