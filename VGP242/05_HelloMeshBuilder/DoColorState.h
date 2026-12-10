#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>

// Swaps between the MeshPC shapes MeshBuilder can make: Space = next shape.
class DoColorState : public BlitzEngine::AppState
{
public:
	void Initialize() override;
	void Terminate() override;
	void Update(float deltaTime) override;
	void Render() override;

private:
	static constexpr size_t kShapeCount = 7;

	BlitzEngine::Graphics::Camera mCamera;
	BlitzEngine::Graphics::VertexShader mVertexShader;
	BlitzEngine::Graphics::PixelShader mPixelShader;
	BlitzEngine::Graphics::ConstantBuffer mTransformBuffer;

	BlitzEngine::Graphics::MeshBuffer mMeshes[kShapeCount];
	size_t mCurrent = 0;
};
