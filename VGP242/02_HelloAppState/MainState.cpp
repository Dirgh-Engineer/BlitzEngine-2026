#include "MainState.h"

using namespace BlitzEngine::Input;

void MainState::Initialize()
{
    LOG("MAIN STATE INITIALIZED");
}

void MainState::Update(float)
{
    if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
        BlitzEngine::MainApp().ChangeState("GameState");
}

void MainState::Terminate()
{
    LOG("MAIN STATE IS TERMINATED");
}
