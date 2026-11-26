#include <BlitzEngine/Inc/BlitzEngine.h>
#include "MeshBuilderState.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    BlitzEngine::AppConfig config;
    config.appName = L"MeshPC Swap - F1-F9 Textures | 1-7 Colors | WASD Orbit | Q/E Zoom";
    config.winWidth = 960;
    config.winHeight = 720;
    auto& app = BlitzEngine::MainApp();
    app.AddState<MeshBuilderState>("MeshBuilderState");
    app.Run(config);
    return 0;
}
