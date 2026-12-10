#include "DoColorState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using Math::Matrix4;
using Math::Vector3;

void DoColorState::Initialize()
{
	GraphicsSystem::Get()->SetClearColor(Colors::Charcoal);

	mCamera.SetPosition({ 0.0f, 2.0f, -7.0f });
	mCamera.SetLookAt(Vector3::Zero);

	// six sides, two triangles each: 36 vertices
	VertexPC vertices[36];
	int next = 0;

	// four corners listed clockwise as seen from outside the cube become two triangles
	auto addFace = [&](const Vector3& p0, const Vector3& p1, const Vector3& p2, const Vector3& p3, const Color& color)
	{
		vertices[next++] = { p0, color };
		vertices[next++] = { p1, color };
		vertices[next++] = { p2, color };

		vertices[next++] = { p0, color };
		vertices[next++] = { p2, color };
		vertices[next++] = { p3, color };
	};

	addFace({ -1, -1, -1 }, { -1, 1, -1 }, { 1, 1, -1 }, { 1, -1, -1 }, Colors::Crimson);	// front  (-Z)
	addFace({ -1, -1, 1 }, { 1, -1, 1 }, { 1, 1, 1 }, { -1, 1, 1 }, Colors::Teal);		// back   (+Z)
	addFace({ 1, -1, -1 }, { 1, 1, -1 }, { 1, 1, 1 }, { 1, -1, 1 }, Colors::Gold);		// right  (+X)
	addFace({ -1, -1, -1 }, { -1, -1, 1 }, { -1, 1, 1 }, { -1, 1, -1 }, Colors::Indigo);	// left   (-X)
	addFace({ -1, 1, -1 }, { -1, 1, 1 }, { 1, 1, 1 }, { 1, 1, -1 }, Colors::Lime);		// top    (+Y)
	addFace({ -1, -1, -1 }, { 1, -1, -1 }, { 1, -1, 1 }, { -1, -1, 1 }, Colors::Coral);	// bottom (-Y)

	mCube.Initialize(vertices, sizeof(VertexPC), 36);

	mVertexShader.Initialize<VertexPC>(L"../../Assets/Shaders/DoTransform.fx");
	mPixelShader.Initialize(L"../../Assets/Shaders/DoTransform.fx");
	mTransformBuffer.Initialize(sizeof(Matrix4));
}

void DoColorState::Terminate()
{
	mTransformBuffer.Terminate();
	mPixelShader.Terminate();
	mVertexShader.Terminate();
	mCube.Terminate();
}

void DoColorState::Update(float deltaTime)
{
	BlitzEngine::UpdateFlyCamera(mCamera, deltaTime);
}

void DoColorState::Render()
{
	mVertexShader.Bind();
	mPixelShader.Bind();
	mTransformBuffer.BindVS(0);

	// local space around (0, 0, 0), so the world matrix is just identity
	const Matrix4 wvp = Matrix4::Identity * mCamera.GetViewMatrix() * mCamera.GetProjectionMatrix();
	mTransformBuffer.Update(&wvp);
	mCube.Render();
}
