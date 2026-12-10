#include "GameState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;

void GameState::Initialize()
{
	GraphicsSystem::Get()->SetClearColor(Colors::Maroon);
}

void GameState::Update(float deltaTime)
{
	if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
	{
		MainApp().ChangeState("MainState");
	}
}
