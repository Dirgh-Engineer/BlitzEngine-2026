#pragma once
#include "Color.h"
#include <Math/Inc/Vector3.h>
#include <cstdint>

namespace BlitzEngine::Graphics
{
    // Vertex formats demonstrated in the Week 05 graphics lesson.
    struct Vertex
    {
        Math::Vector3 position;
        static constexpr uint32_t Format = 0x01;
    };

    struct VertexPC
    {
        Math::Vector3 position;
        Color color;
        static constexpr uint32_t Format = 0x01 | 0x02;
    };
    struct VertexPX
    {
        Math::Vector3 position;
        float u;
        float v;
        static constexpr uint32_t Format = 0x01 | 0x04;
    };
}
