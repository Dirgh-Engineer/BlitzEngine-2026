#include "Precompiled.h"
#include "Texture.h"
#include "GraphicsSystem.h"

#include <DirectXTK/Inc/WICTextureLoader.h>

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

Texture::~Texture()
{
	ASSERT(mShaderResourceView == nullptr, "Texture: Terminate must be called first");
}

Texture::Texture(Texture&& rhs) noexcept
{
	mShaderResourceView = rhs.mShaderResourceView;
	rhs.mShaderResourceView = nullptr;
}

Texture& Texture::operator=(Texture&& rhs) noexcept
{
	if (this != &rhs)
	{
		SafeRelease(mShaderResourceView);
		mShaderResourceView = rhs.mShaderResourceView;
		rhs.mShaderResourceView = nullptr;
	}
	return *this;
}

void Texture::Initialize(const std::filesystem::path& fileName)
{
	// DirectXTK decodes the file with WIC, creates the GPU texture and builds the mip chain
	ID3D11Device* device = GraphicsSystem::Get()->GetDevice();
	ID3D11DeviceContext* context = GraphicsSystem::Get()->GetContext();

	const HRESULT hr = DirectX::CreateWICTextureFromFile(device, context, fileName.c_str(), nullptr, &mShaderResourceView);
	ASSERT(SUCCEEDED(hr), "Texture: could not load %s (was COM initialized?)", fileName.string().c_str());
}

void Texture::Terminate()
{
	SafeRelease(mShaderResourceView);
}

void Texture::BindVS(uint32_t slot) const
{
	GraphicsSystem::Get()->GetContext()->VSSetShaderResources(slot, 1, &mShaderResourceView);
}

void Texture::BindPS(uint32_t slot) const
{
	GraphicsSystem::Get()->GetContext()->PSSetShaderResources(slot, 1, &mShaderResourceView);
}

void Texture::UnbindPS(uint32_t slot)
{
	ID3D11ShaderResourceView* empty = nullptr;
	GraphicsSystem::Get()->GetContext()->PSSetShaderResources(slot, 1, &empty);
}

void* Texture::GetRawData() const
{
	return mShaderResourceView;
}
