#include "DebugState.h"

#include <ImGui/imgui.h>
#include <ImGui/backends/imgui_impl_dx11.h>
#include <ImGui/backends/imgui_impl_win32.h>

#include <algorithm>
#include <filesystem>
#include <iterator>
#include <stdexcept>
#include <string>

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;
using namespace DirectX;

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);
Core::WindowMessageHandler DebugState::sWindowMessages;

namespace
{
    constexpr float PanelWidth = 322.0f;
    constexpr ImGuiSliderFlags ClampInput = ImGuiSliderFlags_AlwaysClamp;
    constexpr const char* ShapeNames[] = {"None", "AABB", "Filled AABB", "Sphere",
        "Ground Plane", "Ground Circle", "Transform"};

    Math::Vector3 Vector(const float values[3])
    {
        return {values[0], values[1], values[2]};
    }

    std::filesystem::path ShaderPath()
    {
        std::wstring executable(32768, L'\0');
        const DWORD length = GetModuleFileNameW(nullptr, executable.data(),
            static_cast<DWORD>(executable.size()));
        if (length == 0 || length >= executable.size())
            throw std::runtime_error("Could not locate the HelloDebug executable.");
        executable.resize(length);
        return std::filesystem::path(executable).parent_path() / L"Assets" / L"Shaders"
            / L"DoTransform.fx";
    }
}

LRESULT CALLBACK DebugState::HandleMessage(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (const auto handled = ImGui_ImplWin32_WndProcHandler(window, message, wParam, lParam))
        return handled;
    return sWindowMessages.ForwardMessage(window, message, wParam, lParam);
}

void DebugState::Initialize()
{
    auto* graphics = GraphicsSystem::Get();
    try
    {
        mSimpleDraw.Initialize(ShaderPath());
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        ImGui::StyleColorsDark();
        auto& style = ImGui::GetStyle();
        style.WindowPadding = {16, 14};
        style.FramePadding = {8, 6};
        style.ItemSpacing = {8, 9};
        style.FrameRounding = 4;
        style.Colors[ImGuiCol_WindowBg] = {0.065f, 0.093f, 0.135f, 1.0f};
        style.Colors[ImGuiCol_FrameBg] = {0.12f, 0.17f, 0.23f, 1.0f};
        style.Colors[ImGuiCol_Header] = {0.12f, 0.31f, 0.39f, 1.0f};
        style.Colors[ImGuiCol_SliderGrab] = {0.24f, 0.75f, 0.83f, 1.0f};
        const HWND window = graphics->GetWindowHandle();
        mWin32Ready = ImGui_ImplWin32_Init(window);
        if (!mWin32Ready)
            throw std::runtime_error("Could not initialize ImGui for Win32.");
        mD3DReady = ImGui_ImplDX11_Init(graphics->GetDevice(), graphics->GetContext());
        if (!mD3DReady)
            throw std::runtime_error("Could not initialize ImGui for Direct3D 11.");
        sWindowMessages.Hook(window, HandleMessage);
        graphics->SetClearColor({0.024f, 0.036f, 0.058f, 1.0f});
        mCamera.Reset();
        mCamera.Zoom(2.5f);
    }
    catch (...)
    {
        Terminate();
        throw;
    }
}

void DebugState::Terminate()
{
    sWindowMessages.Unhook();
    if (mD3DReady)
        ImGui_ImplDX11_Shutdown();
    if (mWin32Ready)
        ImGui_ImplWin32_Shutdown();
    if (ImGui::GetCurrentContext())
        ImGui::DestroyContext();
    mD3DReady = false;
    mWin32Ready = false;
    mSimpleDraw.Terminate();
}

void DebugState::Update(float deltaTime)
{
    if (ImGui::GetIO().WantCaptureKeyboard)
        return;
    const auto* input = InputSystem::Get();
    const float dt = std::clamp(deltaTime, 0.0f, 0.1f);
    const float turn = 1.5f * dt;
    if (input->IsKeyDown(KeyCode::A) || input->IsKeyDown(KeyCode::LEFT)) mCamera.Orbit(-turn, 0);
    if (input->IsKeyDown(KeyCode::D) || input->IsKeyDown(KeyCode::RIGHT)) mCamera.Orbit(turn, 0);
    if (input->IsKeyDown(KeyCode::W) || input->IsKeyDown(KeyCode::UP)) mCamera.Orbit(0, turn);
    if (input->IsKeyDown(KeyCode::S) || input->IsKeyDown(KeyCode::DOWN)) mCamera.Orbit(0, -turn);
    if (input->IsKeyDown(KeyCode::Q)) mCamera.Zoom(-4.0f * dt);
    if (input->IsKeyDown(KeyCode::E)) mCamera.Zoom(4.0f * dt);
    if (input->IsKeyPressed(KeyCode::R))
    {
        mCamera.Reset();
        mCamera.Zoom(2.5f);
    }
}

void DebugState::EditBounds(Bounds& bounds)
{
    // Keep ordered corners even when a value is typed directly.
    if (ImGui::DragFloat3("Minimum XYZ", bounds.minimum, 0.025f, -4.0f, 4.0f, "%.2f", ClampInput))
        for (int axis = 0; axis < 3; ++axis)
            bounds.minimum[axis] = std::min(bounds.minimum[axis], bounds.maximum[axis] - 0.05f);
    if (ImGui::DragFloat3("Maximum XYZ", bounds.maximum, 0.025f, -4.0f, 4.0f, "%.2f", ClampInput))
        for (int axis = 0; axis < 3; ++axis)
            bounds.maximum[axis] = std::max(bounds.maximum[axis], bounds.minimum[axis] + 0.05f);
}

void DebugState::EditRoundShape(RoundShape& shape)
{
    ImGui::SliderFloat("Radius", &shape.radius, 0.15f, 3.0f, "%.2f", ClampInput);
    ImGui::SliderInt("Slices", &shape.slices, 3, 64, "%d", ClampInput);
    ImGui::DragFloat3("Origin XYZ", shape.origin, 0.025f, -3.0f, 3.0f, "%.2f", ClampInput);
}

void DebugState::DrawControls()
{
    static_assert(std::size(ShapeNames) == Transform + 1);
    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize
        | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize;
    ImGui::SetNextWindowPos({20, 20});
    ImGui::SetNextWindowSizeConstraints({PanelWidth, 0}, {PanelWidth, FLT_MAX});
    if (ImGui::Begin("SimpleDraw", nullptr, flags))
    {
        ImGui::PushItemWidth(169);
        ImGui::Combo("Shape", &mShape, ShapeNames, static_cast<int>(std::size(ShapeNames)));
        if (mShape != None)
        {
            ImGui::Separator();
            ImGui::ColorEdit4("Color", mColor, ImGuiColorEditFlags_AlphaBar);
            ImGui::PushID(mShape);
            switch (mShape)
            {
            case AABB: EditBounds(mWireBounds); break;
            case FilledAABB: EditBounds(mSolidBounds); break;
            case Sphere:
                EditRoundShape(mSphere);
                ImGui::SliderInt("Rings", &mSphereRings, 2, 48, "%d", ClampInput);
                break;
            case GroundPlane:
                ImGui::SliderFloat("Size", &mPlaneSize, 1.0f, 14.0f, "%.2f", ClampInput);
                break;
            case GroundCircle: EditRoundShape(mCircle); break;
            case Transform:
                ImGui::DragFloat3("Origin XYZ", mTransformOrigin, 0.025f,
                    -3.0f, 3.0f, "%.2f", ClampInput);
                ImGui::DragFloat3("Rotation XYZ", mTransformRotation, 0.5f,
                    -180.0f, 180.0f, "%.0f deg", ClampInput);
                ImGui::SliderFloat("Axis length", &mAxisLength, 0.25f, 3.0f, "%.2f", ClampInput);
                break;
            }
            ImGui::PopID();
        }
        ImGui::PopItemWidth();
        ImGui::Separator();
        ImGui::TextDisabled("WASD / Arrows  Orbit");
        ImGui::TextDisabled("Q / E  Zoom    R  Reset camera");
    }
    ImGui::End();
}

void DebugState::QueueShape()
{
    const Color color{mColor[0], mColor[1], mColor[2], mColor[3]};
    switch (mShape)
    {
    case AABB:
        mSimpleDraw.AddAABB(Vector(mWireBounds.minimum), Vector(mWireBounds.maximum), color);
        break;
    case FilledAABB:
        mSimpleDraw.AddFilledAABB(Vector(mSolidBounds.minimum), Vector(mSolidBounds.maximum), color);
        break;
    case Sphere:
        mSimpleDraw.AddSphere(mSphere.slices, mSphereRings, mSphere.radius, color, Vector(mSphere.origin));
        break;
    case GroundPlane:
        mSimpleDraw.AddGroundPlane(mPlaneSize, color);
        break;
    case GroundCircle:
        mSimpleDraw.AddGroundCircle(mCircle.slices, mCircle.radius, color, Vector(mCircle.origin));
        break;
    case Transform:
        mSimpleDraw.AddTransform(XMMatrixRotationRollPitchYaw(
            XMConvertToRadians(mTransformRotation[0]), XMConvertToRadians(mTransformRotation[1]),
            XMConvertToRadians(mTransformRotation[2])) * XMMatrixTranslation(
                mTransformOrigin[0], mTransformOrigin[1], mTransformOrigin[2]), mAxisLength, color);
        break;
    }
}

void DebugState::DebugUI()
{
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    DrawControls();

    // Draw after edits so the scene and its controls update in the same frame.
    QueueShape();
    const float width = static_cast<float>(GraphicsSystem::Get()->GetBackBufferWidth());
    mSimpleDraw.Render(mCamera, std::min(0.48f, (PanelWidth + 20.0f) / std::max(width, 1.0f)));
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}
