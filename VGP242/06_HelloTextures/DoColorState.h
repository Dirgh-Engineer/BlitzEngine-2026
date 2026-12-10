#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>

// Four objects, each with its own texture, shown one at a time: Cube, Plane, Sphere, Sky Sphere.
// Space shows the next one.
class DoColorState : public BlitzEngine::AppState
{
public:
	void Initialize() override;
	void Terminate() override;
	void Update(float deltaTime) override;
	void Render() override;

private:
	BlitzEngine::Graphics::Camera mCamera;
	BlitzEngine::Graphics::VertexShader mVertexShader;
	BlitzEngine::Graphics::PixelShader mPixelShader;
	BlitzEngine::Graphics::ConstantBuffer mTransformBuffer;
	BlitzEngine::Graphics::Sampler mSampler;

	BlitzEngine::Graphics::MeshBuffer mCube;
	BlitzEngine::Graphics::MeshBuffer mPlane;
	BlitzEngine::Graphics::MeshBuffer mSphere;
	BlitzEngine::Graphics::MeshBuffer mSkySphere;

	BlitzEngine::Graphics::TextureId mCubeTexture = 0;
	BlitzEngine::Graphics::TextureId mPlaneTexture = 0;
	BlitzEngine::Graphics::TextureId mSphereTexture = 0;
	BlitzEngine::Graphics::TextureId mSkyTexture = 0;

	int mCurrent = 0;	// 0 = cube, 1 = plane, 2 = sphere, 3 = sky sphere
};
