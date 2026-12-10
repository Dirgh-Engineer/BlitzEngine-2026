#include "Precompiled.h"
#include "Sampler.h"
#include "GraphicsSystem.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

namespace
{
	D3D11_FILTER ToD3DFilter(Sampler::Filter filter)
	{
		switch (filter)
		{
		case Sampler::Filter::Point: return D3D11_FILTER_MIN_MAG_MIP_POINT;
		case Sampler::Filter::Linear: return D3D11_FILTER_MIN_MAG_MIP_LINEAR;
		case Sampler::Filter::Anisotropic: return D3D11_FILTER_ANISOTROPIC;
		}
		return D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	}

	D3D11_TEXTURE_ADDRESS_MODE ToD3DAddressMode(Sampler::AddressMode mode)
	{
		switch (mode)
		{
		case Sampler::AddressMode::Border: return D3D11_TEXTURE_ADDRESS_BORDER;
		case Sampler::AddressMode::Clamp: return D3D11_TEXTURE_ADDRESS_CLAMP;
		case Sampler::AddressMode::Mirror: return D3D11_TEXTURE_ADDRESS_MIRROR;
		case Sampler::AddressMode::Wrap: return D3D11_TEXTURE_ADDRESS_WRAP;
		}
		return D3D11_TEXTURE_ADDRESS_WRAP;
	}
}

Sampler::~Sampler()
{
	ASSERT(mSampler == nullptr, "Sampler: Terminate must be called first");
}

void Sampler::Initialize(Filter filter, AddressMode addressMode)
{
	const D3D11_TEXTURE_ADDRESS_MODE address = ToD3DAddressMode(addressMode);

	D3D11_SAMPLER_DESC desc{};
	desc.Filter = ToD3DFilter(filter);
	desc.AddressU = address;
	desc.AddressV = address;
	desc.AddressW = address;
	desc.MaxAnisotropy = 8;
	desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	desc.BorderColor[0] = desc.BorderColor[1] = desc.BorderColor[2] = desc.BorderColor[3] = 0.0f;
	desc.MinLOD = 0.0f;
	desc.MaxLOD = D3D11_FLOAT32_MAX;

	const HRESULT hr = GraphicsSystem::Get()->GetDevice()->CreateSamplerState(&desc, &mSampler);
	ASSERT(SUCCEEDED(hr), "Sampler: failed to create the sampler state");
}

void Sampler::Terminate()
{
	SafeRelease(mSampler);
}

void Sampler::BindPS(uint32_t slot) const
{
	GraphicsSystem::Get()->GetContext()->PSSetSamplers(slot, 1, &mSampler);
}

void Sampler::BindVS(uint32_t slot) const
{
	GraphicsSystem::Get()->GetContext()->VSSetSamplers(slot, 1, &mSampler);
}
