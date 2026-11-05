#include "DoColorState.h"

#include <cmath>
#include <iterator>
#include <vector>

using namespace BlitzEngine;
using namespace BlitzEngine::Input;

void DoColorState::Initialize()
{
    struct Vertex
    {
        Math::Vector3 position;
        Color color;
    };

    const D3D11_INPUT_ELEMENT_DESC layout[] =
    {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
          D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0,
          D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
    };

    // Triforce: three separate triangles.
    const Color gold = Colors::Gold;
    const Vertex triforce[] =
    {
        {{-0.28f,  0.06f, 0.0f}, gold},
        {{ 0.00f,  0.58f, 0.0f}, gold},
        {{ 0.28f,  0.06f, 0.0f}, gold},

        {{-0.59f, -0.48f, 0.0f}, gold},
        {{-0.31f,  0.04f, 0.0f}, gold},
        {{-0.03f, -0.48f, 0.0f}, gold},

        {{ 0.03f, -0.48f, 0.0f}, gold},
        {{ 0.31f,  0.04f, 0.0f}, gold},
        {{ 0.59f, -0.48f, 0.0f}, gold},
    };

    // Diamond: four outline edges give four triangles.
    const Math::Vector3 diamondOutline[] =
    {
        { 0.00f,  0.62f, 0.0f},
        { 0.47f,  0.00f, 0.0f},
        { 0.00f, -0.62f, 0.0f},
        {-0.47f,  0.00f, 0.0f},
    };

    // Heart: ten outline edges give ten triangles.
    const Math::Vector3 heartOutline[] =
    {
        { 0.00f,  0.26f, 0.0f},
        { 0.23f,  0.52f, 0.0f},
        { 0.47f,  0.46f, 0.0f},
        { 0.58f,  0.22f, 0.0f},
        { 0.48f, -0.05f, 0.0f},
        { 0.00f, -0.59f, 0.0f},
        {-0.48f, -0.05f, 0.0f},
        {-0.58f,  0.22f, 0.0f},
        {-0.47f,  0.46f, 0.0f},
        {-0.23f,  0.52f, 0.0f},
    };

    const auto makeTriangles = [](const auto& outline, const Color& color)
        {
            std::vector<Vertex> vertices;
            const std::size_t count = std::size(outline);
            vertices.reserve(count * 3);

            for (std::size_t i = 0; i < count; ++i)
            {
                vertices.push_back({ {0.0f, 0.0f, 0.0f}, color });
                vertices.push_back({ outline[i], color });
                vertices.push_back({ outline[(i + 1) % count], color });
            }

            return vertices;
        };

    const auto diamond = makeTriangles(diamondOutline, Colors::Cyan);
    const auto heart = makeTriangles(heartOutline, Colors::Red);

    // Cracked portal: fourteen ring triangles and three floating shards.
    const Color outerColor{ 0.34f, 0.06f, 0.65f, 1.0f };
    const Color innerColor{ 0.05f, 0.95f, 1.00f, 1.0f };

    const auto ringVertex = [](int point, float radius, const Color& color)
        {
            constexpr float angleStep = 0.785398163f; // 45 degrees in radians.
            const float angle = -static_cast<float>(point) * angleStep;
            return Vertex{
                {radius * std::cos(angle), radius * std::sin(angle), 0.0f},
                color
            };
        };

    std::vector<Vertex> portal;
    portal.reserve(17 * 3);

    // Build seven octagon segments, leaving the upper-right segment open.
    for (int i = 0; i < 7; ++i)
    {
        const Vertex outerA = ringVertex(i, 0.65f, outerColor);
        const Vertex outerB = ringVertex(i + 1, 0.65f, outerColor);
        const Vertex innerA = ringVertex(i, 0.42f, innerColor);
        const Vertex innerB = ringVertex(i + 1, 0.42f, innerColor);

        portal.insert(portal.end(), {
            outerA, outerB, innerA,
            innerA, outerB, innerB
            });
    }

    const Vertex shards[] =
    {
        {{0.47f, 0.19f, 0.0f}, outerColor},
        {{0.53f, 0.37f, 0.0f}, innerColor},
        {{0.60f, 0.23f, 0.0f}, Colors::White},

        {{0.62f, 0.42f, 0.0f}, outerColor},
        {{0.70f, 0.56f, 0.0f}, Colors::White},
        {{0.74f, 0.45f, 0.0f}, innerColor},

        {{0.71f, 0.20f, 0.0f}, outerColor},
        {{0.80f, 0.29f, 0.0f}, innerColor},
        {{0.81f, 0.17f, 0.0f}, Colors::White},
    };
    portal.insert(portal.end(), std::begin(shards), std::end(shards));

    mShapes[0].Initialize(L"DoColor.fx", triforce, sizeof(Vertex),
        ARRAYSIZE(triforce), layout, ARRAYSIZE(layout));
    mShapes[1].Initialize(L"DoColor.fx", diamond.data(), sizeof(Vertex),
        static_cast<UINT>(diamond.size()), layout, ARRAYSIZE(layout));
    mShapes[2].Initialize(L"DoColor.fx", heart.data(), sizeof(Vertex),
        static_cast<UINT>(heart.size()), layout, ARRAYSIZE(layout));
    mShapes[3].Initialize(L"DoColor.fx", portal.data(), sizeof(Vertex),
        static_cast<UINT>(portal.size()), layout, ARRAYSIZE(layout));

    mShapeIndex = 0;
}

void DoColorState::Update(float)
{
    if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
        mShapeIndex = (mShapeIndex + 1) % mShapes.size();
}

void DoColorState::Render()
{
    mShapes[mShapeIndex].Render();
}

void DoColorState::Terminate()
{
    for (auto& shape : mShapes)
        shape.Terminate();
}