#include "DoColorState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;
using Math::Matrix4;
using Math::Vector3;

void DoColorState::Initialize()
{
	GraphicsSystem::Get()->SetClearColor(Colors::Navy);

	mCamera.SetPosition({ 0.0f, 3.0f, -7.0f });
	mCamera.SetLookAt(Vector3::Zero);

	// every shape is built around the origin, so they can all be drawn with the same world matrix
	mMeshes[0].Initialize(MeshBuilder::CreateCubePC(2.0f));
	mMeshes[1].Initialize(MeshBuilder::CreateRectanglePC(3.0f, 1.2f, 1.8f));
	mMeshes[2].Initialize(MeshBuilder::CreatePyramidPC(4, 1.5f, 2.5f));
	mMeshes[3].Initialize(MeshBuilder::CreatePlanePC(8, 8, 0.5f, true));
	mMeshes[4].Initialize(MeshBuilder::CreatePlanePC(8, 8, 0.5f, false));
	mMeshes[5].Initialize(MeshBuilder::CreateCylinderPC(32, 4));
	mMeshes[6].Initialize(MeshBuilder::CreateSpherePC(32, 16, 1.5f));

	mVertexShader.Initialize<VertexPC>(L"../../Assets/Shaders/DoTransform.fx");
	mPixelShader.Initialize(L"../../Assets/Shaders/DoTransform.fx");
	mTransformBuffer.Initialize(sizeof(Matrix4));
}

void DoColorState::Terminate()
{
	mTransformBuffer.Terminate();
	mPixelShader.Terminate();
	mVertexShader.Terminate();
	for (MeshBuffer& mesh : mMeshes)
	{
		mesh.Terminate();
	}
}

void DoColorState::Update(float deltaTime)
{
	if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
	{
		mCurrent = (mCurrent + 1) % kShapeCount;
	}

	BlitzEngine::UpdateFlyCamera(mCamera, deltaTime);
}

void DoColorState::Render()
{
	mVertexShader.Bind();
	mPixelShader.Bind();
	mTransformBuffer.BindVS(0);

	const Matrix4 wvp = Matrix4::Identity * mCamera.GetViewMatrix() * mCamera.GetProjectionMatrix();
	mTransformBuffer.Update(&wvp);
	mMeshes[mCurrent].Render();
}
