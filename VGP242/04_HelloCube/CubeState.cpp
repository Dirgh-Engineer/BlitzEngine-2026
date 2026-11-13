#include "CubeState.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <stdexcept>
#include <string>

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;
using namespace DirectX;

namespace
{
    std::filesystem::path GetShaderPath()
    {
        std::wstring executable(32768, L'\0');
        const DWORD length = GetModuleFileNameW(nullptr, executable.data(),
            static_cast<DWORD>(executable.size()));
        if (length == 0 || length >= executable.size())
            throw std::runtime_error("Cannot locate HelloCube executable");
        executable.resize(length);
        const auto path = std::filesystem::path(executable).parent_path()
            / L"Assets" / L"Shaders" / L"HelloCube.fx";
        if (!std::filesystem::exists(path))
            throw std::runtime_error("HelloCube shader is missing: " + path.string());
        return path;
    }
}

void CubeState::Initialize()
{
    mVertices.clear();
    mVertices.reserve(36);

    // SIX faces, TWO triangles per face, THREE vertices per triangle.
    // Positions are LOCAL to (0,0,0); winding produces outward-facing normals.
    // All positions lie at +/-1, making a 2x2x2 cube with no extra geometry.
    const Color cyan    { 0.00f, 0.93f, 1.00f, 1.00f };
    const Color purple  { 0.55f, 0.17f, 1.00f, 1.00f };
    const Color magenta { 1.00f, 0.08f, 0.70f, 1.00f };
    const Color blue    { 0.10f, 0.35f, 1.00f, 1.00f };
    const Color violet  { 0.75f, 0.19f, 1.00f, 1.00f };
    const Color teal    { 0.00f, 0.67f, 0.82f, 1.00f };

    auto addFace = [this](Math::Vector3 a, Math::Vector3 b,
        Math::Vector3 c, Math::Vector3 d, Color color)
    {
        mVertices.push_back({ a, color });
        mVertices.push_back({ b, color });
        mVertices.push_back({ c, color });
        mVertices.push_back({ a, color });
        mVertices.push_back({ c, color });
        mVertices.push_back({ d, color });
    };

    addFace({-1,-1,-1}, {-1, 1,-1}, { 1, 1,-1}, { 1,-1,-1}, cyan);    // front
    addFace({ 1,-1, 1}, { 1, 1, 1}, {-1, 1, 1}, {-1,-1, 1}, purple);  // back
    addFace({-1,-1, 1}, {-1, 1, 1}, {-1, 1,-1}, {-1,-1,-1}, magenta); // left
    addFace({ 1,-1,-1}, { 1, 1,-1}, { 1, 1, 1}, { 1,-1, 1}, blue);    // right
    addFace({-1, 1,-1}, {-1, 1, 1}, { 1, 1, 1}, { 1, 1,-1}, violet);  // top
    addFace({-1,-1, 1}, {-1,-1,-1}, { 1,-1,-1}, { 1,-1, 1}, teal);    // bottom

    mCamera.Reset();
    mElapsed = 0.0f;
    mRotation = 0.0f;
    mAutoRotate = true;

    mMesh.Initialize(mVertices.data(), sizeof(VertexPC),
        static_cast<uint32_t>(mVertices.size()));
    const auto shaderPath = GetShaderPath();
    mVertexShader.Initialize(shaderPath, VertexPC::Format);
    mPixelShader.Initialize(shaderPath);
    mTransformBuffer.Initialize();
    mTransformBuffer.BindVS(0);
    mTransformBuffer.BindPS(0);
    GraphicsSystem::Get()->SetClearColor({0.006f, 0.004f, 0.020f, 1.0f});
}

void CubeState::Terminate()
{
    mTransformBuffer.Terminate();
    mPixelShader.Terminate();
    mVertexShader.Terminate();
    mMesh.Terminate();
    mVertices.clear();
}

void CubeState::Update(float deltaTime)
{
    auto* input = InputSystem::Get();
    deltaTime = std::clamp(deltaTime, 0.0f, 0.1f);
    mElapsed += deltaTime;
    if (input->IsKeyPressed(KeyCode::SPACE)) mAutoRotate = !mAutoRotate;
    if (mAutoRotate) mRotation += deltaTime * 0.36f;

    const float orbit = 1.7f * deltaTime;
    const float zoom = 3.0f * deltaTime;
    if (input->IsKeyDown(KeyCode::A) || input->IsKeyDown(KeyCode::LEFT))  mCamera.Orbit(-orbit, 0.0f);
    if (input->IsKeyDown(KeyCode::D) || input->IsKeyDown(KeyCode::RIGHT)) mCamera.Orbit( orbit, 0.0f);
    if (input->IsKeyDown(KeyCode::W) || input->IsKeyDown(KeyCode::UP))    mCamera.Orbit(0.0f,  orbit);
    if (input->IsKeyDown(KeyCode::S) || input->IsKeyDown(KeyCode::DOWN))  mCamera.Orbit(0.0f, -orbit);
    if (input->IsKeyDown(KeyCode::Q)) mCamera.Zoom(-zoom);
    if (input->IsKeyDown(KeyCode::E)) mCamera.Zoom( zoom);
    if (input->IsKeyPressed(KeyCode::R)) { mCamera.Reset(); mRotation = 0.0f; }
}

void CubeState::Render()
{
    const float aspect = GraphicsSystem::Get()->GetBackBufferAspectRatio();
    const XMMATRIX world = XMMatrixRotationY(mRotation)
        * XMMatrixRotationX(0.10f * std::sin(mElapsed * 0.65f));
    const XMMATRIX wvp = world * mCamera.GetViewMatrix()
        * mCamera.GetProjectionMatrix(aspect);
    TransformData constants{};
    // HLSL uses mul(row-vector, matrix); transpose for HLSL's default column-major packing.
    XMStoreFloat4x4(&constants.worldViewProjection, XMMatrixTranspose(wvp));
    constants.effects = { mElapsed, 0.12f, 1.0f, 0.0f };
    mTransformBuffer.Update(constants);
    mTransformBuffer.BindVS(0);
    mTransformBuffer.BindPS(0);
    mVertexShader.Bind();
    mPixelShader.Bind();
    mMesh.Render();
}
