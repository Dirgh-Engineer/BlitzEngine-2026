#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>

// indexed hexagon, position-only DoSomething shader
class DoSomethingState : public BlitzEngine::AppState
{
public:
	void Initialize() override;
	void Terminate() override;
	void Update(float deltaTime) override;
	void Render() override;

private:
	BlitzEngine::Graphics::MeshBuffer mFill;
	BlitzEngine::Graphics::VertexShader mVertexShader;
	BlitzEngine::Graphics::PixelShader mPixelShader;
};
