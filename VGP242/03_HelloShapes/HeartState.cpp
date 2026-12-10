#include "HeartState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;

void HeartState::Initialize()
{
	GraphicsSystem::Get()->SetClearColor(Colors::Charcoal);

	// clip space is square, the window is not; scaling x by 1/aspect keeps the heart undistorted
	const float sx = 1.0f / GraphicsSystem::Get()->GetBackBufferAspectRatio();

	constexpr int segments = 48;
	constexpr float scale = 0.9f / 17.0f;	// the curve is about 34 wide and 30 tall; this fits it inside -1..1

	// classic parametric heart; t grows clockwise, so each (center, rim i, rim i+1) triangle faces the camera
	VertexPC rim[segments + 1];
	for (int i = 0; i <= segments; ++i)
	{
		const float t = Math::Constants::TwoPi * static_cast<float>(i) / segments;
		const float s = Math::Sin(t);
		const float x = 16.0f * s * s * s;
		const float y = 13.0f * Math::Cos(t) - 5.0f * Math::Cos(2.0f * t) - 2.0f * Math::Cos(3.0f * t) - Math::Cos(4.0f * t);
		rim[i] = { { x * scale * sx, (y + 1.0f) * scale, 0.0f }, Colors::Crimson };
	}

	VertexPC vertices[segments * 3];
	for (int i = 0; i < segments; ++i)
	{
		vertices[i * 3 + 0] = { { 0.0f, 0.1f * 0.9f, 0.0f }, Colors::Pink };
		vertices[i * 3 + 1] = rim[i];
		vertices[i * 3 + 2] = rim[i + 1];
	}

	mMesh.Initialize(vertices, sizeof(VertexPC), segments * 3);
	mVertexShader.Initialize<VertexPC>(L"../../Assets/Shaders/DoColor.fx");
	mPixelShader.Initialize(L"../../Assets/Shaders/DoColor.fx");
}

void HeartState::Terminate()
{
	mPixelShader.Terminate();
	mVertexShader.Terminate();
	mMesh.Terminate();
}

void HeartState::Update(float deltaTime)
{
	if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
	{
		MainApp().ChangeState("DoColorState");
	}
}

void HeartState::Render()
{
	mVertexShader.Bind();
	mPixelShader.Bind();
	mMesh.Render();
}
