#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>

// five-pointed star, DoColor shader
class DoColorState : public BlitzEngine::AppState
{
public:
	void Initialize() override;
	void Terminate() override;
	void Update(float deltaTime) override;
	void Render() override;

private:
	BlitzEngine::Graphics::MeshBuffer mMesh;
	BlitzEngine::Graphics::VertexShader mVertexShader;
	BlitzEngine::Graphics::PixelShader mPixelShader;
};
