#include "Precompiled.h"
#include "App.h"
#include <utility>

using namespace BlitzEngine;
using namespace BlitzEngine::Core;
using namespace BlitzEngine::Graphics;

using namespace BlitzEngine::Input;

void App::Run(const AppConfig& config)
{
    LOG("App Started");

    Window window;
    window.Initialize(GetModuleHandle(nullptr), config.appName, config.winWidth, config.winHeight);
    AppState fallbackState;
    AppState* active = nullptr;

    try
    {
        if (window.IsActive())
        {
            const auto handle = window.GetWindowHandle();
            GraphicsSystem::StaticInitialize(handle, false);
            InputSystem::StaticInitialize(handle);

            auto* graphics = GraphicsSystem::Get();
            auto* input = InputSystem::Get();
            auto* initial = mCurrentState ? mCurrentState : &fallbackState;
            mIsRunning = true;
            initial->Initialize();
            active = initial;
            TimeUtil::GetDeltaTime();

            while (mIsRunning)
            {
                window.ProcessMessage();
                input->Update();
                if (!window.IsActive() || input->IsKeyPressed(KeyCode::ESCAPE))
                    break;

                if (mNextState)
                {
                    auto* next = std::exchange(mNextState, nullptr);
                    std::exchange(active, nullptr)->Terminate();
                    mCurrentState = next;
                    next->Initialize();
                    active = next;
                }

                active->Update(TimeUtil::GetDeltaTime());
                if (!mIsRunning)
                    break;

                graphics->BeginRender();
                active->Render();
                active->DebugUI();
                graphics->EndRender();
            }
        }
        if (active)
            std::exchange(active, nullptr)->Terminate();
    }
    catch (const std::exception& error)
    {
        if (active)
            active->Terminate();
        MessageBoxA(window.IsActive() ? window.GetWindowHandle() : nullptr,
            error.what(), "BlitzEngine", MB_OK | MB_ICONERROR);
    }

    mIsRunning = false;
    mNextState = nullptr;
    InputSystem::StaticTerminate();
    GraphicsSystem::StaticTerminate();
    window.Terminate();
    LOG("App Is Terminating");
}

void App::Quit()
{
    mIsRunning = false;
}
void App::ChangeState(const std::string& stateName)
{
    auto iter = mAppStates.find(stateName);
    if (iter != mAppStates.end())
        mNextState = iter->second.get();
}
