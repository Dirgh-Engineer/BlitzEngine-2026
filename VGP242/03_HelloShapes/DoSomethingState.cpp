#include "DoSomethingState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Input;

void DoSomethingState::Initialize()
{
    struct Vertex
    {
        Math::Vector3 position;
    };
    const Vertex vertices[] =
    {
        { { -0.5f, 0.0f, 0.0f } },
        { {  0.0f, 0.5f, 0.0f } },
        { {  0.5f, 0.0f, 0.0f } },
    };
    const D3D11_INPUT_ELEMENT_DESC layout[] =
    {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
    };
    mTriangle.Initialize(L"DoSomething.fx", vertices, sizeof(Vertex), ARRAYSIZE(vertices), layout, ARRAYSIZE(layout));
}

void DoSomethingState::Update(float)
{
    if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
        MainApp().ChangeState("DoColorState");
}

void DoSomethingState::Render()
{
    mTriangle.Render();
}

void DoSomethingState::Terminate()
{
    mTriangle.Terminate();
}
