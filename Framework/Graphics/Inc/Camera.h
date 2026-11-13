#pragma once
#include <DirectXMath.h>

namespace BlitzEngine::Graphics
{
    // Orbit camera centered on the cube's local origin.
    class Camera final
    {
    public:
        void Orbit(float yawDelta, float pitchDelta);
        void Zoom(float distanceDelta);
        void Reset();
        DirectX::XMMATRIX GetViewMatrix() const;
        DirectX::XMMATRIX GetProjectionMatrix(float aspectRatio) const;
    private:
        float mYaw = 0.65f;
        float mPitch = 0.35f;
        float mDistance = 5.0f;
    };
}
