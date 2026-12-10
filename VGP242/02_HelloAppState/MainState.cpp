#include "MainState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;

void MainState::Initialize()
{
	GraphicsSystem::Get()->SetClearColor(Colors::Indigo);
}

void MainState::Update(float deltaTime)
{
	if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
	{
		MainApp().ChangeState("GameState");
	}
}
