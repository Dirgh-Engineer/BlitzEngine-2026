#include "GameState.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using Math::Matrix4;
using Math::Vector3;

void GameState::Initialize()
{
	mCamera.SetPosition({ 0.0f, 45.0f, -85.0f });
	mCamera.SetLookAt(Vector3::Zero);

	// the render target is square, so its camera is too
	mTargetCamera.SetAspectRatio(1.0f);
	mRenderTarget.Initialize(512, 512, RenderTarget::Format::RGBA_U8);

	mVertexShader.Initialize<VertexPX>(L"../../Assets/Shaders/DoTexture.fx");
	mPixelShader.Initialize(L"../../Assets/Shaders/DoTexture.fx");
	mTransformBuffer.Initialize(sizeof(Matrix4));
	mSampler.Initialize(Sampler::Filter::Linear, Sampler::AddressMode::Wrap);

	TextureManager* textures = TextureManager::Get();
	mSkyMesh.Initialize(MeshBuilder::CreateSkySpherePX(48, 24, 900.0f));
	mSkyTexture = textures->LoadTexture(L"skysphere/space.jpg");

	// each body gets its own sphere (the asteroid comes from the obj file) and its own texture
	for (int i = 0; i < kBodyCount; ++i)
	{
		if (i == kAsteroid)
		{
			mMeshes[i].Initialize(MeshBuilder::CreateOBJPX(L"../../Assets/Models/Asteroid/asteroid.obj", 1.0f));
		}
		else
		{
			mMeshes[i].Initialize(MeshBuilder::CreateSpherePX(32, 16, 1.0f));
		}
		mTextures[i] = textures->LoadTexture(kTextureFiles[i]);

		mOrbitSpeed[i] = 1.0f;
		mSpinSpeed[i] = 1.0f;
		mOrbitAngle[i] = 0.7f * static_cast<float>(i);	// start spread out around the sun
	}
}

void GameState::Terminate()
{
	TextureManager* textures = TextureManager::Get();
	for (int i = 0; i < kBodyCount; ++i)
	{
		textures->ReleaseTexture(mTextures[i]);
		mMeshes[i].Terminate();
	}
	textures->ReleaseTexture(mSkyTexture);
	mSkyMesh.Terminate();

	mSampler.Terminate();
	mTransformBuffer.Terminate();
	mPixelShader.Terminate();
	mVertexShader.Terminate();
	mRenderTarget.Terminate();
}

void GameState::Update(float deltaTime)
{
	for (int i = 0; i < kBodyCount; ++i)
	{
		mOrbitAngle[i] += deltaTime * kOrbitSpeed[i] * mOrbitSpeed[i] * mOrbitSpeedScale;
		mSpinAngle[i] += deltaTime * kSpinSpeed[i] * mSpinSpeed[i] * mSpinSpeedScale;
	}

	BlitzEngine::UpdateFlyCamera(mCamera, deltaTime);

	// the second camera follows the selected body, a few body sizes away
	const Vector3 target = GetPosition(mSelected);
	const float distance = kScale[mSelected] * 5.0f;
	mTargetCamera.SetPosition(target + Vector3(0.0f, distance * 0.35f, -distance));
	mTargetCamera.SetLookAt(target);
}

Vector3 GameState::GetPosition(int body) const
{
	if (body == kSun)
	{
		return Vector3::Zero;
	}
	if (body == kAsteroid)
	{
		return Vector3(-20.0f, 6.0f, 30.0f);	// parked off to the side of the planets
	}

	const Vector3 around(
		Math::Cos(mOrbitAngle[body]) * kOrbitRadius[body],
		0.0f,
		Math::Sin(mOrbitAngle[body]) * kOrbitRadius[body]);

	// the moon circles wherever the earth is
	return (body == kMoon) ? GetPosition(kEarth) + around : around;
}

Matrix4 GameState::GetWorld(int body) const
{
	return Matrix4::Scaling(kScale[body]) * Matrix4::RotationY(mSpinAngle[body]) * Matrix4::Translation(GetPosition(body));
}

void GameState::DrawScene(const Camera& camera)
{
	mVertexShader.Bind();
	mPixelShader.Bind();
	mTransformBuffer.BindVS(0);
	mSampler.BindPS(0);

	TextureManager* textures = TextureManager::Get();
	const Matrix4 viewProjection = camera.GetViewMatrix() * camera.GetProjectionMatrix();

	// one constant buffer, rewritten for every object
	auto draw = [&](const MeshBuffer& mesh, TextureId texture, const Matrix4& world)
	{
		const Matrix4 wvp = world * viewProjection;
		mTransformBuffer.Update(&wvp);
		textures->BindPS(texture, 0);
		mesh.Render();
	};

	// the sky travels with the camera so it always looks far away
	draw(mSkyMesh, mSkyTexture, Matrix4::Translation(camera.GetPosition()));

	for (int i = 0; i < kBodyCount; ++i)
	{
		draw(mMeshes[i], mTextures[i], GetWorld(i));
	}
}

void GameState::Render()
{
	// what the locked camera sees goes into the render target first
	mRenderTarget.BeginRender(Colors::Black);
	DrawScene(mTargetCamera);
	mRenderTarget.EndRender();

	DrawScene(mCamera);

	if (mShowRings)
	{
		for (int i = kSun + 1; i < kMoon; ++i)
		{
			SimpleDraw::AddGroundCircle(96, kOrbitRadius[i], Colors::Slate);
		}
	}
	SimpleDraw::Render(mCamera);
}

void GameState::DebugUI()
{
	ImGui::Begin("Solar System", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

	ImGui::Checkbox("Show orbit rings", &mShowRings);
	ImGui::SliderFloat("Orbit speed", &mOrbitSpeedScale, 0.0f, 10.0f);
	ImGui::SliderFloat("Spin speed", &mSpinSpeedScale, 0.0f, 10.0f);

	if (ImGui::CollapsingHeader("Each planet"))
	{
		for (int i = kSun + 1; i <= kMoon; ++i)
		{
			ImGui::PushID(i);
			ImGui::Text("%s", kNames[i]);
			ImGui::SliderFloat("Orbit", &mOrbitSpeed[i], 0.0f, 5.0f);
			ImGui::SliderFloat("Spin", &mSpinSpeed[i], 0.0f, 5.0f);
			ImGui::PopID();
		}
	}

	ImGui::Separator();
	ImGui::Combo("Camera locks onto", &mSelected, kNames, kBodyCount);
	ImGui::Image(mRenderTarget.GetRawData(), ImVec2(256.0f, 256.0f));

	ImGui::End();
}
