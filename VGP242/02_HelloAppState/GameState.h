#pragma once
#include <BlitzEngine/Inc/BlitzEngine.h>

class GameState final : public BlitzEngine::AppState
{
public:
    void Initialize() override;
    void Update(float deltaTime) override;
    void Terminate() override;
};
