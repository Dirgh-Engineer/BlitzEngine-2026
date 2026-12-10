#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>

// A hand-built cube: 6 sides x 2 triangles = 36 vertices in local space around (0, 0, 0).
// Fly around it with the camera.
class DoColorState : public BlitzEngine::AppState
{
public:
	void Initialize() override;
	void Terminate() override;
	void Update(float deltaTime) override;
	void Render() override;

private:
	BlitzEngine::Graphics::Camera mCamera;
	BlitzEngine::Graphics::MeshBuffer mCube;
	BlitzEngine::Graphics::VertexShader mVertexShader;
	BlitzEngine::Graphics::PixelShader mPixelShader;
	BlitzEngine::Graphics::ConstantBuffer mTransformBuffer;
};
