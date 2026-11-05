#include <BlitzEngine/Inc/BlitzEngine.h>
#include "MainState.h"
#include "GameState.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    BlitzEngine::AppConfig config;
    config.appName = L"Hello App State";
    auto& app = BlitzEngine::MainApp();
    app.AddState<MainState>("MainState");
    app.AddState<GameState>("GameState");
    app.Run(config);
    return 0;
}
