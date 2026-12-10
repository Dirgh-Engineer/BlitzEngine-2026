#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>

// Shows one color; Space hands over to GameState.
class MainState : public BlitzEngine::AppState
{
public:
	void Initialize() override;
	void Update(float deltaTime) override;
};
