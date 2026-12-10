#include "GameState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;
using Math::Matrix4;
using Math::Vector3;

void GameState::Initialize()
{
	GraphicsSystem::Get()->SetClearColor(Colors::Charcoal);

	mCamera.SetPosition({ 4.0f, 4.0f, -8.0f });
	mCamera.SetLookAt({ 0.0f, 1.0f, 0.0f });
}

void GameState::Terminate()
{
}

void GameState::Update(float deltaTime)
{
	BlitzEngine::UpdateFlyCamera(mCamera, deltaTime);
}

void GameState::Render()
{
	switch (mShape)
	{
	case Shape::Line:
		SimpleDraw::AddLine(mLineStart, mLineEnd, mShapeColor);
		break;
	case Shape::Face:
		SimpleDraw::AddFace(mFaceA, mFaceB, mFaceC, mShapeColor);
		break;
	case Shape::AABB:
		SimpleDraw::AddAABB(mBoxMin, mBoxMax, mShapeColor);
		break;
	case Shape::FilledAABB:
		SimpleDraw::AddFilledAABB(mBoxMin, mBoxMax, mShapeColor);
		break;
	case Shape::Sphere:
		SimpleDraw::AddSphere(static_cast<uint32_t>(mSphereSlices), static_cast<uint32_t>(mSphereRings), mSphereRadius, mShapeColor, mSphereOrigin);
		break;
	case Shape::GroundPlane:
		SimpleDraw::AddGroundPlane(mPlaneSize, mShapeColor);
		break;
	case Shape::GroundCircle:
		SimpleDraw::AddGroundCircle(static_cast<uint32_t>(mCircleSlices), mCircleRadius, mShapeColor, mCircleOrigin);
		break;
	case Shape::Transform:
	{
		constexpr float degreesToRadians = Math::Constants::Pi / 180.0f;
		const Matrix4 matrix = Matrix4::Scaling(mTransformScale)
			* Matrix4::RotationX(mTransformRotationDegrees.x * degreesToRadians)
			* Matrix4::RotationY(mTransformRotationDegrees.y * degreesToRadians)
			* Matrix4::RotationZ(mTransformRotationDegrees.z * degreesToRadians)
			* Matrix4::Translation(mTransformPosition);
		SimpleDraw::AddTransform(matrix);
		break;
	}
	}

	SimpleDraw::Render(mCamera);
}

void GameState::DebugUI()
{
	ImGui::Begin("Debug Lab", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

	ImGui::Text("%.1f FPS", ImGui::GetIO().Framerate);
	ImGui::Separator();

	static const char* kShapeNames[] =
	{
		"Line", "Face (triangle)", "AABB (outline)", "Filled AABB", "Sphere", "Ground plane", "Ground circle", "Transform (axes)"
	};
	int shape = static_cast<int>(mShape);
	if (ImGui::Combo("Shape", &shape, kShapeNames, IM_ARRAYSIZE(kShapeNames)))
	{
		mShape = static_cast<Shape>(shape);
	}

	// the transform axes carry their own colors, every other shape takes the picked color
	if (mShape != Shape::Transform)
	{
		ImGui::ColorEdit4("Color", &mShapeColor.r);
	}

	ImGui::Separator();
	switch (mShape)
	{
	case Shape::Line:
		ImGui::DragFloat3("Start", &mLineStart.x, 0.05f);
		ImGui::DragFloat3("End", &mLineEnd.x, 0.05f);
		break;
	case Shape::Face:
		ImGui::DragFloat3("Corner A", &mFaceA.x, 0.05f);
		ImGui::DragFloat3("Corner B", &mFaceB.x, 0.05f);
		ImGui::DragFloat3("Corner C", &mFaceC.x, 0.05f);
		break;
	case Shape::AABB:
	case Shape::FilledAABB:
		ImGui::DragFloat3("Min corner", &mBoxMin.x, 0.05f);
		ImGui::DragFloat3("Max corner", &mBoxMax.x, 0.05f);
		break;
	case Shape::Sphere:
		ImGui::DragFloat("Radius", &mSphereRadius, 0.05f, 0.1f, 10.0f);
		ImGui::SliderInt("Slices", &mSphereSlices, 3, 48);
		ImGui::SliderInt("Rings", &mSphereRings, 2, 24);
		ImGui::DragFloat3("Origin", &mSphereOrigin.x, 0.05f);
		break;
	case Shape::GroundPlane:
		ImGui::DragFloat("Size", &mPlaneSize, 0.1f, 1.0f, 40.0f);
		break;
	case Shape::GroundCircle:
		ImGui::DragFloat("Radius", &mCircleRadius, 0.05f, 0.1f, 20.0f);
		ImGui::SliderInt("Slices", &mCircleSlices, 3, 128);
		ImGui::DragFloat3("Origin", &mCircleOrigin.x, 0.05f);
		break;
	case Shape::Transform:
		ImGui::DragFloat("Scale", &mTransformScale, 0.05f, 0.1f, 10.0f);
		ImGui::DragFloat3("Rotation (degrees)", &mTransformRotationDegrees.x, 0.5f);
		ImGui::DragFloat3("Position", &mTransformPosition.x, 0.05f);
		break;
	}

	ImGui::End();
}
