#pragma once

#include <BlitzEngine/Inc/BlitzEngine.h>

// Solar system: a sky sphere, the sun, nine planets that orbit it and spin, a moon around the earth and
// an asteroid loaded from an .obj file. Every object has its own MeshBuffer, texture and transform;
// they all share one vertex shader, one pixel shader, one constant buffer and one sampler.
//
// The ImGui panel toggles the orbit rings, changes the speeds, and picks the body that a second camera
// locks onto. What that camera sees is drawn into a render target and shown inside the panel.
class GameState : public BlitzEngine::AppState
{
public:
	void Initialize() override;
	void Terminate() override;
	void Update(float deltaTime) override;
	void Render() override;
	void DebugUI() override;

private:
	// body order: the sun, nine planets, the moon, the asteroid
	static constexpr int kSun = 0;
	static constexpr int kEarth = 3;
	static constexpr int kMoon = 10;
	static constexpr int kAsteroid = 11;
	static constexpr int kBodyCount = 12;

	static constexpr const char* kNames[kBodyCount] =
	{
		"Sun", "Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune", "Pluto", "Moon", "Asteroid"
	};
	static constexpr const wchar_t* kTextureFiles[kBodyCount] =
	{
		L"planets/sun.jpg", L"planets/mercury.jpg", L"planets/venus.jpg", L"earth.jpg", L"planets/mars.jpg",
		L"planets/jupiter.jpg", L"planets/saturn.jpg", L"planets/uranus.jpg", L"planets/neptune.jpg",
		L"planets/pluto.jpg", L"planets/pluto.jpg", L"misc/concrete.jpg"
	};

	// size of each body
	static constexpr float kScale[kBodyCount] =
	{
		3.5f, 0.5f, 0.9f, 1.0f, 0.7f, 2.4f, 2.0f, 1.5f, 1.4f, 0.4f, 0.3f, 1.2f
	};
	// distance from what it circles (the sun, or the earth for the moon)
	static constexpr float kOrbitRadius[kBodyCount] =
	{
		0.0f, 8.0f, 11.5f, 15.0f, 19.0f, 27.0f, 35.0f, 43.0f, 50.0f, 57.0f, 2.0f, 0.0f
	};
	// radians per second around the orbit (the "year") and around its own axis (the "day")
	static constexpr float kOrbitSpeed[kBodyCount] =
	{
		0.0f, 1.6f, 1.17f, 1.0f, 0.8f, 0.43f, 0.32f, 0.23f, 0.18f, 0.14f, 3.0f, 0.0f
	};
	static constexpr float kSpinSpeed[kBodyCount] =
	{
		0.15f, 0.3f, -0.2f, 2.0f, 1.9f, 4.0f, 3.6f, -2.5f, 2.4f, 0.4f, 1.0f, 0.8f
	};

	BlitzEngine::Math::Vector3 GetPosition(int body) const;
	BlitzEngine::Math::Matrix4 GetWorld(int body) const;
	void DrawScene(const BlitzEngine::Graphics::Camera& camera);

	BlitzEngine::Graphics::Camera mCamera;			// the one you fly around with
	BlitzEngine::Graphics::Camera mTargetCamera;	// locked onto the selected body

	BlitzEngine::Graphics::VertexShader mVertexShader;
	BlitzEngine::Graphics::PixelShader mPixelShader;
	BlitzEngine::Graphics::ConstantBuffer mTransformBuffer;
	BlitzEngine::Graphics::Sampler mSampler;
	BlitzEngine::Graphics::RenderTarget mRenderTarget;

	BlitzEngine::Graphics::MeshBuffer mSkyMesh;
	BlitzEngine::Graphics::TextureId mSkyTexture = 0;

	BlitzEngine::Graphics::MeshBuffer mMeshes[kBodyCount];
	BlitzEngine::Graphics::TextureId mTextures[kBodyCount] = {};

	float mOrbitAngle[kBodyCount] = {};
	float mSpinAngle[kBodyCount] = {};

	// ImGui values
	bool mShowRings = true;
	float mOrbitSpeedScale = 1.0f;
	float mSpinSpeedScale = 1.0f;
	float mOrbitSpeed[kBodyCount] = {};	// per body multipliers, all start at 1
	float mSpinSpeed[kBodyCount] = {};
	int mSelected = kEarth;
};
