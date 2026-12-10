#include "DoColorState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;
using BlitzEngine::Math::Vector3;
using namespace BlitzEngine::Math::Constants;

void DoColorState::Initialize()
{
	GraphicsSystem::Get()->SetClearColor(Colors::Navy);

	// clip space is square, the window is not; scaling x by 1/aspect keeps the star undistorted
	const float sx = 1.0f / GraphicsSystem::Get()->GetBackBufferAspectRatio();

	constexpr int corners = 10;	// 5 tips alternating with 5 inner points
	constexpr float outerRadius = 0.85f;
	constexpr float innerRadius = 0.36f;

	VertexPC rim[corners + 1];
	for (int i = 0; i <= corners; ++i)
	{
		const bool isTip = (i % 2 == 0);
		const float radius = isTip ? outerRadius : innerRadius;
		const float angle = HalfPi - TwoPi * static_cast<float>(i) / corners;	// clockwise from the top
		rim[i] = { { Math::Cos(angle) * radius * sx, Math::Sin(angle) * radius, 0.0f }, isTip ? Colors::Gold : Colors::Orange };
	}

	// one triangle per corner: the white middle, this rim point, the next rim point
	VertexPC vertices[corners * 3];
	for (int i = 0; i < corners; ++i)
	{
		vertices[i * 3 + 0] = { { 0.0f, 0.0f, 0.0f }, Colors::White };
		vertices[i * 3 + 1] = rim[i];
		vertices[i * 3 + 2] = rim[i + 1];
	}

	mMesh.Initialize(vertices, sizeof(VertexPC), corners * 3);
	mVertexShader.Initialize<VertexPC>(L"../../Assets/Shaders/DoColor.fx");
	mPixelShader.Initialize(L"../../Assets/Shaders/DoColor.fx");
}

void DoColorState::Terminate()
{
	mPixelShader.Terminate();
	mVertexShader.Terminate();
	mMesh.Terminate();
}

void DoColorState::Update(float deltaTime)
{
	if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
	{
		MainApp().ChangeState("DoSomethingState");
	}
}

void DoColorState::Render()
{
	mVertexShader.Bind();
	mPixelShader.Bind();
	mMesh.Render();
}
