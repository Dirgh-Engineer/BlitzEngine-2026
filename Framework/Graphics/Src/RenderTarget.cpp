#include "Precompiled.h"
#include "RenderTarget.h"
#include "GraphicsSystem.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

namespace
{
	DXGI_FORMAT ToDXGI(RenderTarget::Format format)
	{
		return (format == RenderTarget::Format::RGBA_F32) ? DXGI_FORMAT_R32G32B32A32_FLOAT : DXGI_FORMAT_R8G8B8A8_UNORM;
	}
}

RenderTarget::~RenderTarget()
{
	ASSERT(mRenderTargetView == nullptr && mDepthStencilView == nullptr, "RenderTarget: Terminate must be called first");
}

void RenderTarget::Initialize(const std::filesystem::path&)
{
	ASSERT(false, "RenderTarget: loading from a file is not supported");
}

void RenderTarget::Initialize(uint32_t width, uint32_t height, Format format)
{
	ID3D11Device* device = GraphicsSystem::Get()->GetDevice();

	D3D11_TEXTURE2D_DESC desc{};
	desc.Width = width;
	desc.Height = height;
	desc.MipLevels = 1;
	desc.ArraySize = 1;
	desc.Format = ToDXGI(format);
	desc.SampleDesc.Count = 1;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

	ID3D11Texture2D* color = nullptr;
	HRESULT hr = device->CreateTexture2D(&desc, nullptr, &color);
	ASSERT(SUCCEEDED(hr), "RenderTarget: could not create the color texture");
	hr = device->CreateShaderResourceView(color, nullptr, &mShaderResourceView);
	ASSERT(SUCCEEDED(hr), "RenderTarget: could not create the shader resource view");
	hr = device->CreateRenderTargetView(color, nullptr, &mRenderTargetView);
	ASSERT(SUCCEEDED(hr), "RenderTarget: could not create the render target view");
	SafeRelease(color);

	desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	ID3D11Texture2D* depth = nullptr;
	hr = device->CreateTexture2D(&desc, nullptr, &depth);
	ASSERT(SUCCEEDED(hr), "RenderTarget: could not create the depth texture");
	hr = device->CreateDepthStencilView(depth, nullptr, &mDepthStencilView);
	ASSERT(SUCCEEDED(hr), "RenderTarget: could not create the depth stencil view");
	SafeRelease(depth);

	mViewport.Width = static_cast<float>(width);
	mViewport.Height = static_cast<float>(height);
	mViewport.MaxDepth = 1.0f;
}

void RenderTarget::Terminate()
{
	SafeRelease(mDepthStencilView);
	SafeRelease(mRenderTargetView);
	Texture::Terminate();
}

void RenderTarget::BeginRender(const Color& clearColor)
{
	ID3D11DeviceContext* context = GraphicsSystem::Get()->GetContext();

	UINT viewportCount = 1;
	context->OMGetRenderTargets(1, &mPreviousRenderTarget, &mPreviousDepthStencil);
	context->RSGetViewports(&viewportCount, &mPreviousViewport);

	context->ClearRenderTargetView(mRenderTargetView, &clearColor.r);
	context->ClearDepthStencilView(mDepthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);
	context->OMSetRenderTargets(1, &mRenderTargetView, mDepthStencilView);
	context->RSSetViewports(1, &mViewport);
}

void RenderTarget::EndRender()
{
	ID3D11DeviceContext* context = GraphicsSystem::Get()->GetContext();
	context->OMSetRenderTargets(1, &mPreviousRenderTarget, mPreviousDepthStencil);
	context->RSSetViewports(1, &mPreviousViewport);

	SafeRelease(mPreviousRenderTarget);
	SafeRelease(mPreviousDepthStencil);
}
