#pragma once

#include "TrianglePipeline.h"

#include <array>
#include <cstddef>

class DoColorState final : public BlitzEngine::AppState
{
public:
    void Initialize() override;
    void Update(float deltaTime) override;
    void Render() override;
    void Terminate() override;

private:
    std::array<TrianglePipeline, 4> mShapes;
    std::size_t mShapeIndex = 0;
};