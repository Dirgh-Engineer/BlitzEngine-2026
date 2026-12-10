#include "DoSomethingState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;
using BlitzEngine::Math::Vector3;
using namespace BlitzEngine::Math::Constants;

void DoSomethingState::Initialize()
{
	GraphicsSystem::Get()->SetClearColor(Colors::Charcoal);
	const float sx = 1.0f / GraphicsSystem::Get()->GetBackBufferAspectRatio();

	constexpr uint32_t sides = 6;

	// angle grows clockwise from the top
	auto rim = [&](uint32_t i, float radius)
	{
		const float angle = HalfPi - TwoPi * static_cast<float>(i) / sides;
		return VertexP{ { Math::Cos(angle) * radius * sx, Math::Sin(angle) * radius, 0.0f } };
	};

	// filled hexagon: a center vertex and six rim vertices, drawn with indices as a fan
	VertexP fillVertices[sides + 1];
	uint32_t fillIndices[sides * 3];
	fillVertices[0] = { Vector3::Zero };
	for (uint32_t i = 0; i < sides; ++i)
	{
		fillVertices[1 + i] = rim(i, 0.55f);
		fillIndices[i * 3 + 0] = 0;
		fillIndices[i * 3 + 1] = 1 + i;
		fillIndices[i * 3 + 2] = 1 + (i + 1) % sides;
	}

	mFill.Initialize(fillVertices, sizeof(VertexP), sides + 1, fillIndices, sides * 3);

	mVertexShader.Initialize<VertexP>(L"../../Assets/Shaders/DoSomething.fx");
	mPixelShader.Initialize(L"../../Assets/Shaders/DoSomething.fx");
}

void DoSomethingState::Terminate()
{
	mPixelShader.Terminate();
	mVertexShader.Terminate();
	mFill.Terminate();
}

void DoSomethingState::Update(float deltaTime)
{
	if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
	{
		MainApp().ChangeState("HeartState");
	}
}

void DoSomethingState::Render()
{
	mVertexShader.Bind();
	mPixelShader.Bind();
	mFill.Render();
}
