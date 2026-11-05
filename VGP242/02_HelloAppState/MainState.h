#pragma once
#include <BlitzEngine/Inc/BlitzEngine.h>

class MainState final : public BlitzEngine::AppState
{
public:
    void Initialize() override;
    void Update(float deltaTime) override;
    void Terminate() override;
};
