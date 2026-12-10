#include "DoColorState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;
using Math::Matrix4;

void DoColorState::Initialize()
{
	mCamera.SetPosition({ 0.0f, 1.0f, -8.0f });
	mCamera.SetLookAt({ 0.0f, 0.0f, 0.0f });

	mCube.Initialize(MeshBuilder::CreateCubePX(1.0f));
	mPlane.Initialize(MeshBuilder::CreatePlanePX(1, 1, 4.0f, false));
	mSphere.Initialize(MeshBuilder::CreateSpherePX(48, 24, 1.0f));
	mSkySphere.Initialize(MeshBuilder::CreateSkySpherePX(48, 24, 500.0f));

	mVertexShader.Initialize<VertexPX>(L"../../Assets/Shaders/DoTexture.fx");
	mPixelShader.Initialize(L"../../Assets/Shaders/DoTexture.fx");
	mTransformBuffer.Initialize(sizeof(Matrix4));
	mSampler.Initialize(Sampler::Filter::Linear, Sampler::AddressMode::Wrap);

	TextureManager* textures = TextureManager::Get();
	mCubeTexture = textures->LoadTexture(L"misc/concrete.jpg");
	mPlaneTexture = textures->LoadTexture(L"water/water_texture.jpg");
	mSphereTexture = textures->LoadTexture(L"earth.jpg");
	mSkyTexture = textures->LoadTexture(L"skysphere/space.jpg");
}

void DoColorState::Terminate()
{
	TextureManager* textures = TextureManager::Get();
	textures->ReleaseTexture(mSkyTexture);
	textures->ReleaseTexture(mSphereTexture);
	textures->ReleaseTexture(mPlaneTexture);
	textures->ReleaseTexture(mCubeTexture);

	mSampler.Terminate();
	mTransformBuffer.Terminate();
	mPixelShader.Terminate();
	mVertexShader.Terminate();
	mSkySphere.Terminate();
	mSphere.Terminate();
	mPlane.Terminate();
	mCube.Terminate();
}

void DoColorState::Update(float deltaTime)
{
	if (InputSystem::Get()->IsKeyPressed(KeyCode::SPACE))
	{
		mCurrent = (mCurrent + 1) % 4;
	}

	BlitzEngine::UpdateFlyCamera(mCamera, deltaTime);
}

void DoColorState::Render()
{
	mVertexShader.Bind();
	mPixelShader.Bind();
	mTransformBuffer.BindVS(0);
	mSampler.BindPS(0);

	const Matrix4 viewProjection = mCamera.GetViewMatrix() * mCamera.GetProjectionMatrix();
	auto draw = [&](const MeshBuffer& mesh, TextureId texture, const Matrix4& world)
	{
		const Matrix4 wvp = world * viewProjection;
		mTransformBuffer.Update(&wvp);
		TextureManager::Get()->BindPS(texture, 0);
		mesh.Render();
	};

	// only the current object is drawn
	switch (mCurrent)
	{
	case 0: draw(mCube, mCubeTexture, Matrix4::Scaling(3.0f)); break;
	case 1: draw(mPlane, mPlaneTexture, Matrix4::Identity); break;
	case 2: draw(mSphere, mSphereTexture, Matrix4::Scaling(3.0f)); break;
	case 3: draw(mSkySphere, mSkyTexture, Matrix4::Translation(mCamera.GetPosition())); break;	// follows the camera so you stay inside it
	}
}
