#pragma once

#include "Common.h"

namespace BlitzEngine::Graphics
{
	// Camera that treats the Y axis as up, so it cannot look straight up or down.
	class Camera
	{
	public:
		enum class ProjectionMode
		{
			Perspective,
			Orthographic
		};

		void SetMode(ProjectionMode mode);

		void SetPosition(const Math::Vector3& position);
		void SetDirection(const Math::Vector3& direction);
		void SetLookAt(const Math::Vector3& target);

		// perspective parameters
		void SetFov(float fov);
		void SetAspectRatio(float ratio);

		// orthographic parameters
		void SetSize(float width, float height);

		void SetNearPlane(float nearPlane);
		void SetFarPlane(float farPlane);

		void Walk(float distance);		// along the view direction
		void Strafe(float distance);	// sideways
		void Rise(float distance);		// along world up

		void Yaw(float radians);
		void Pitch(float radians);
		void Zoom(float amount);		// positive narrows the field of view

		const Math::Vector3& GetPosition() const { return mPosition; }
		const Math::Vector3& GetDirection() const { return mDirection; }

		Math::Matrix4 GetViewMatrix() const;
		Math::Matrix4 GetProjectionMatrix() const;
		Math::Matrix4 GetPerspectiveMatrix() const;
		Math::Matrix4 GetOrthographicMatrix() const;

	private:
		ProjectionMode mProjectionMode = ProjectionMode::Perspective;

		Math::Vector3 mPosition = Math::Vector3::Zero;
		Math::Vector3 mDirection = Math::Vector3::ZAxis;

		float mFov = 60.0f * Math::Constants::DegToRad;
		float mAspectRatio = 0.0f;	// 0 = follow the back buffer

		float mWidth = 0.0f;		// 0 = follow the back buffer
		float mHeight = 0.0f;

		float mNearPlane = 0.01f;
		float mFarPlane = 10000.0f;
	};
}
