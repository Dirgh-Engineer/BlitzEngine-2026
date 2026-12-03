#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>
#include <Core/Inc/WindowMessageHandler.h>
#include <Graphics/Inc/SimpleDraw.h>

class DebugState final : public BlitzEngine::AppState
{
public:
    void Initialize() override;
    void Terminate() override;
    void Update(float deltaTime) override;
    void DebugUI() override;

private:
    enum Shape { None, AABB, FilledAABB, Sphere, GroundPlane, GroundCircle, Transform };
    struct Bounds
    {
        float minimum[3] = {-0.95f, -0.80f, -0.90f};
        float maximum[3] = { 0.95f,  0.80f,  0.90f};
    };
    struct RoundShape
    {
        float origin[3] = {};
        float radius = 1.25f;
        int slices = 32;
    };

    static LRESULT CALLBACK HandleMessage(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    static void EditBounds(Bounds& bounds);
    static void EditRoundShape(RoundShape& shape);
    void DrawControls();
    void QueueShape();

    static BlitzEngine::Core::WindowMessageHandler sWindowMessages;
    BlitzEngine::Graphics::SimpleDraw mSimpleDraw;
    BlitzEngine::Graphics::Camera mCamera;
    bool mWin32Ready = false;
    bool mD3DReady = false;
    int mShape = Sphere;
    float mColor[4] = {0.29f, 0.85f, 0.94f, 1.0f};
    Bounds mWireBounds;
    Bounds mSolidBounds;
    RoundShape mSphere;
    int mSphereRings = 16;
    float mPlaneSize = 6.0f;
    RoundShape mCircle;
    float mTransformOrigin[3] = {};
    float mTransformRotation[3] = {};
    float mAxisLength = 1.65f;
};
