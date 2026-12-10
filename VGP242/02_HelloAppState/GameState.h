#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>

// Shows one color; Space hands over to MainState.
class GameState : public BlitzEngine::AppState
{
public:
	void Initialize() override;
	void Update(float deltaTime) override;
};
