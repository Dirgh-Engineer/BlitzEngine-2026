#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>

// A lab bench for ImGui and SimpleDraw: the combo box picks one SimpleDraw shape, and the panel
// only shows the values that shape uses. All the values live here, so they keep their setting
// when you switch away from a shape and back.
class GameState : public BlitzEngine::AppState
{
public:
	void Initialize() override;
	void Terminate() override;
	void Update(float deltaTime) override;
	void Render() override;
	void DebugUI() override;

private:
	enum class Shape
	{
		Line,
		Face,
		AABB,
		FilledAABB,
		Sphere,
		GroundPlane,
		GroundCircle,
		Transform
	};

	BlitzEngine::Graphics::Camera mCamera;

	Shape mShape = Shape::Sphere;
	BlitzEngine::Graphics::Color mShapeColor = BlitzEngine::Graphics::Colors::Gold;

	// AddLine
	BlitzEngine::Math::Vector3 mLineStart{ -2.0f, 0.5f, 0.0f };
	BlitzEngine::Math::Vector3 mLineEnd{ 2.0f, 2.5f, 1.0f };

	// AddFace (one triangle)
	BlitzEngine::Math::Vector3 mFaceA{ -1.5f, 0.0f, 0.0f };
	BlitzEngine::Math::Vector3 mFaceB{ 0.0f, 2.5f, 0.0f };
	BlitzEngine::Math::Vector3 mFaceC{ 1.5f, 0.0f, 0.0f };

	// AddAABB and AddFilledAABB share the same two corners
	BlitzEngine::Math::Vector3 mBoxMin{ -1.0f, 0.0f, -1.0f };
	BlitzEngine::Math::Vector3 mBoxMax{ 1.0f, 2.0f, 1.0f };

	// AddSphere
	int mSphereSlices = 24;
	int mSphereRings = 12;
	float mSphereRadius = 1.5f;
	BlitzEngine::Math::Vector3 mSphereOrigin{ 0.0f, 1.5f, 0.0f };

	// AddGroundPlane
	float mPlaneSize = 10.0f;

	// AddGroundCircle
	int mCircleSlices = 32;
	float mCircleRadius = 3.0f;
	BlitzEngine::Math::Vector3 mCircleOrigin{ 0.0f, 0.0f, 0.0f };

	// AddTransform (the matrix is built from these)
	float mTransformScale = 2.0f;
	BlitzEngine::Math::Vector3 mTransformRotationDegrees{ 0.0f, 30.0f, 0.0f };
	BlitzEngine::Math::Vector3 mTransformPosition{ 0.0f, 1.0f, 0.0f };
};
