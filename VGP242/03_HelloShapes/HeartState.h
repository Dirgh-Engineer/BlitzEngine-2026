#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>

// heart drawn as a fan of 48 triangles around its middle, DoColor shader
class HeartState : public BlitzEngine::AppState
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
