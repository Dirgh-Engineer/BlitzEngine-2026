#include "GameState.h"

using namespace BlitzEngine::Input;

void GameState::Initialize()
{
    LOG("GAME STATE INITIALIZED");
}

void GameState::Update(float)
{
    if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
        BlitzEngine::MainApp().ChangeState("MainState");
}

void GameState::Terminate()
{
    LOG("GAME STATE IS TERMINATED");
}
