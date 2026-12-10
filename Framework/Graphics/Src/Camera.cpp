#include "Precompiled.h"
#include "Camera.h"
#include "GraphicsSystem.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

namespace
{
	constexpr float kMinFov = 10.0f * Math::Constants::DegToRad;
	constexpr float kMaxFov = 120.0f * Math::Constants::DegToRad;

	Math::Vector3 GetRight(const Math::Vector3& direction)
	{
		return Math::Normalize(Math::Cross(Math::Vector3::YAxis, direction));
	}
}

void Camera::SetMode(ProjectionMode mode)
{
	mProjectionMode = mode;
}

void Camera::SetFov(float fov)
{
	mFov = Math::Clamp(fov, kMinFov, kMaxFov);
}

void Camera::SetAspectRatio(float ratio)
{
	mAspectRatio = ratio;
}

void Camera::SetSize(float width, float height)
{
	mWidth = width;
	mHeight = height;
}

void Camera::SetNearPlane(float nearPlane)
{
	mNearPlane = nearPlane;
}

void Camera::SetFarPlane(float farPlane)
{
	mFarPlane = farPlane;
}

void Camera::SetPosition(const Math::Vector3& position)
{
	mPosition = position;
}

void Camera::SetDirection(const Math::Vector3& direction)
{
	const Math::Vector3 dir = Math::Normalize(direction);
	// refuse directions that are (almost) parallel to the up axis
	if (Math::Dot(dir, dir) > 0.0f && std::abs(Math::Dot(dir, Math::Vector3::YAxis)) < 0.995f)
	{
		mDirection = dir;
	}
}

void Camera::SetLookAt(const Math::Vector3& target)
{
	SetDirection(target - mPosition);
}

void Camera::Walk(float distance)
{
	mPosition += mDirection * distance;
}

void Camera::Strafe(float distance)
{
	mPosition += GetRight(mDirection) * distance;
}

void Camera::Rise(float distance)
{
	mPosition += Math::Vector3::YAxis * distance;
}

void Camera::Yaw(float radians)
{
	mDirection = Math::Normalize(Math::TransformNormal(mDirection, Math::Matrix4::RotationY(radians)));
}

void Camera::Pitch(float radians)
{
	const Math::Matrix4 rotation = Math::Matrix4::RotationAxis(GetRight(mDirection), radians);
	SetDirection(Math::TransformNormal(mDirection, rotation));
}

void Camera::Zoom(float amount)
{
	mFov = Math::Clamp(mFov - amount, kMinFov, kMaxFov);
}

Math::Matrix4 Camera::GetViewMatrix() const
{
	const Math::Vector3 look = mDirection;
	const Math::Vector3 right = GetRight(look);
	const Math::Vector3 up = Math::Normalize(Math::Cross(look, right));

	return Math::Matrix4(
		right.x, up.x, look.x, 0.0f,
		right.y, up.y, look.y, 0.0f,
		right.z, up.z, look.z, 0.0f,
		-Math::Dot(right, mPosition), -Math::Dot(up, mPosition), -Math::Dot(look, mPosition), 1.0f);
}

Math::Matrix4 Camera::GetProjectionMatrix() const
{
	return (mProjectionMode == ProjectionMode::Perspective) ? GetPerspectiveMatrix() : GetOrthographicMatrix();
}

Math::Matrix4 Camera::GetPerspectiveMatrix() const
{
	const float aspect = (mAspectRatio > 0.0f) ? mAspectRatio : GraphicsSystem::Get()->GetBackBufferAspectRatio();
	const float h = 1.0f / std::tan(mFov * 0.5f);
	const float w = h / aspect;
	const float q = mFarPlane / (mFarPlane - mNearPlane);

	return Math::Matrix4(
		w, 0.0f, 0.0f, 0.0f,
		0.0f, h, 0.0f, 0.0f,
		0.0f, 0.0f, q, 1.0f,
		0.0f, 0.0f, -mNearPlane * q, 0.0f);
}

Math::Matrix4 Camera::GetOrthographicMatrix() const
{
	const float width = (mWidth > 0.0f) ? mWidth : static_cast<float>(GraphicsSystem::Get()->GetBackBufferWidth());
	const float height = (mHeight > 0.0f) ? mHeight : static_cast<float>(GraphicsSystem::Get()->GetBackBufferHeight());
	const float range = mFarPlane - mNearPlane;

	return Math::Matrix4(
		2.0f / width, 0.0f, 0.0f, 0.0f,
		0.0f, 2.0f / height, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f / range, 0.0f,
		0.0f, 0.0f, -mNearPlane / range, 1.0f);
}
