#pragma once
#include "TrianglePipeline.h"

class DoSomethingState final : public BlitzEngine::AppState
{
public:
    void Initialize() override;
    void Update(float deltaTime) override;
    void Render() override;
    void Terminate() override;

private:
    TrianglePipeline mTriangle;
};
