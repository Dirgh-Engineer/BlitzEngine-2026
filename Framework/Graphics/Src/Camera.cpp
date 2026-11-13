#include "Precompiled.h"
#include "../Inc/Camera.h"
#include <algorithm>
#include <cmath>

using namespace BlitzEngine::Graphics;

void Camera::Orbit(float yawDelta, float pitchDelta)
{
    mYaw += yawDelta;
    mPitch = std::clamp(mPitch + pitchDelta, -1.5f, 1.5f);
}

void Camera::Zoom(float distanceDelta)
{
    mDistance = std::clamp(mDistance + distanceDelta, 2.0f, 15.0f);
}

void Camera::Reset()
{
    mYaw = 0.65f;
    mPitch = 0.35f;
    mDistance = 5.0f;
}

DirectX::XMMATRIX Camera::GetViewMatrix() const
{
    using namespace DirectX;
    const float horizontal = mDistance * std::cos(mPitch);
    const XMVECTOR eye = XMVectorSet(horizontal * std::sin(mYaw),
        mDistance * std::sin(mPitch), -horizontal * std::cos(mYaw), 1.0f);
    return XMMatrixLookAtLH(eye, XMVectorZero(), XMVectorSet(0, 1, 0, 0));
}

DirectX::XMMATRIX Camera::GetProjectionMatrix(float aspectRatio) const
{
    return DirectX::XMMatrixPerspectiveFovLH(DirectX::XM_PIDIV4,
        aspectRatio > 0.0f ? aspectRatio : 1.0f, 0.1f, 100.0f);
}
