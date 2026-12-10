#include "Precompiled.h"
#include "GraphicsSystem.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

namespace
{
	std::unique_ptr<GraphicsSystem> sGraphicsSystem;
	Core::WindowMessageHandler sMessageHandler;
}

void GraphicsSystem::StaticInitialize(HWND window, bool fullscreen)
{
	ASSERT(sGraphicsSystem == nullptr, "GraphicsSystem: already initialized");
	sGraphicsSystem = std::make_unique<GraphicsSystem>();
	sGraphicsSystem->Initialize(window, fullscreen);
}

void GraphicsSystem::StaticTerminate()
{
	if (sGraphicsSystem != nullptr)
	{
		sGraphicsSystem->Terminate();
		sGraphicsSystem.reset();
	}
}

GraphicsSystem* GraphicsSystem::Get()
{
	ASSERT(sGraphicsSystem != nullptr, "GraphicsSystem: not initialized");
	return sGraphicsSystem.get();
}

GraphicsSystem::~GraphicsSystem()
{
	ASSERT(mDevice == nullptr && mContext == nullptr, "GraphicsSystem: Terminate must be called first");
}

void GraphicsSystem::Initialize(HWND window, bool fullscreen)
{
	RECT client{};
	GetClientRect(window, &client);
	mWidth = std::max<uint32_t>(1u, static_cast<uint32_t>(client.right - client.left));
	mHeight = std::max<uint32_t>(1u, static_cast<uint32_t>(client.bottom - client.top));

	DXGI_SWAP_CHAIN_DESC swapChainDesc{};
	swapChainDesc.BufferCount = 2;
	swapChainDesc.BufferDesc.Width = mWidth;
	swapChainDesc.BufferDesc.Height = mHeight;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
	swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.OutputWindow = window;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.SampleDesc.Quality = 0;
	swapChainDesc.Windowed = fullscreen ? FALSE : TRUE;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	const D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0 };

	UINT flags = 0;
#if defined(_DEBUG)
	flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	auto createDevice = [&](UINT createFlags, UINT levelCount)
	{
		return D3D11CreateDeviceAndSwapChain(
			nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createFlags,
			featureLevels, levelCount, D3D11_SDK_VERSION,
			&swapChainDesc, &mSwapChain, &mDevice, nullptr, &mContext);
	};

	HRESULT hr = createDevice(flags, 2);
	if (hr == E_INVALIDARG)
	{
		// older runtimes do not know feature level 11.1
		hr = createDevice(flags, 1);
	}
	if (FAILED(hr) && (flags & D3D11_CREATE_DEVICE_DEBUG) != 0)
	{
		// the debug layer is an optional Windows feature; run without it
		flags &= ~static_cast<UINT>(D3D11_CREATE_DEVICE_DEBUG);
		hr = createDevice(flags, 2);
		if (hr == E_INVALIDARG)
		{
			hr = createDevice(flags, 1);
		}
	}
	ASSERT(SUCCEEDED(hr), "GraphicsSystem: failed to create the device and swap chain");

	CreateBackBufferViews();
	sMessageHandler.Hook(window, GraphicsSystem::GraphicsSystemMessageHandler);
}

void GraphicsSystem::Terminate()
{
	sMessageHandler.Unhook();

	if (mContext != nullptr)
	{
		mContext->ClearState();
	}
	SafeRelease(mDepthView);
	SafeRelease(mDepthBuffer);
	SafeRelease(mRenderTargetView);
	SafeRelease(mSwapChain);
	SafeRelease(mContext);
	SafeRelease(mDevice);
}

void GraphicsSystem::BeginRender()
{
	ResetRenderTarget();
	ResetViewport();
	mContext->ClearRenderTargetView(mRenderTargetView, &mClearColor.r);
	mContext->ClearDepthStencilView(mDepthView, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
}

void GraphicsSystem::EndRender()
{
	mSwapChain->Present(mVSync, 0);
}

void GraphicsSystem::ToggleFullScreen()
{
	BOOL fullscreen = FALSE;
	mSwapChain->GetFullscreenState(&fullscreen, nullptr);
	mSwapChain->SetFullscreenState(!fullscreen, nullptr);
}

void GraphicsSystem::ResetRenderTarget()
{
	mContext->OMSetRenderTargets(1, &mRenderTargetView, mDepthView);
}

void GraphicsSystem::ResetViewport()
{
	mContext->RSSetViewports(1, &mViewport);
}

void GraphicsSystem::Resize(uint32_t width, uint32_t height)
{
	if (width == 0 || height == 0 || mSwapChain == nullptr)
	{
		return;	// minimized
	}

	mContext->OMSetRenderTargets(0, nullptr, nullptr);
	SafeRelease(mRenderTargetView);
	SafeRelease(mDepthView);
	SafeRelease(mDepthBuffer);

	if (width != mWidth || height != mHeight)
	{
		const HRESULT hr = mSwapChain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0);
		ASSERT(SUCCEEDED(hr), "GraphicsSystem: failed to resize the swap chain");
		mWidth = width;
		mHeight = height;
	}

	CreateBackBufferViews();
}

void GraphicsSystem::CreateBackBufferViews()
{
	ID3D11Texture2D* backBuffer = nullptr;
	HRESULT hr = mSwapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
	ASSERT(SUCCEEDED(hr), "GraphicsSystem: failed to get the back buffer");

	hr = mDevice->CreateRenderTargetView(backBuffer, nullptr, &mRenderTargetView);
	ASSERT(SUCCEEDED(hr), "GraphicsSystem: failed to create the render target view");
	SafeRelease(backBuffer);

	D3D11_TEXTURE2D_DESC depthDesc{};
	depthDesc.Width = mWidth;
	depthDesc.Height = mHeight;
	depthDesc.MipLevels = 1;
	depthDesc.ArraySize = 1;
	depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthDesc.SampleDesc.Count = 1;
	depthDesc.SampleDesc.Quality = 0;
	depthDesc.Usage = D3D11_USAGE_DEFAULT;
	depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

	hr = mDevice->CreateTexture2D(&depthDesc, nullptr, &mDepthBuffer);
	ASSERT(SUCCEEDED(hr), "GraphicsSystem: failed to create the depth buffer");

	hr = mDevice->CreateDepthStencilView(mDepthBuffer, nullptr, &mDepthView);
	ASSERT(SUCCEEDED(hr), "GraphicsSystem: failed to create the depth view");

	mViewport = {};
	mViewport.Width = static_cast<float>(mWidth);
	mViewport.Height = static_cast<float>(mHeight);
	mViewport.MinDepth = 0.0f;
	mViewport.MaxDepth = 1.0f;

	ResetRenderTarget();
	ResetViewport();
}

LRESULT CALLBACK GraphicsSystem::GraphicsSystemMessageHandler(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (sGraphicsSystem != nullptr && message == WM_SIZE && wParam != SIZE_MINIMIZED)
	{
		sGraphicsSystem->Resize(LOWORD(lParam), HIWORD(lParam));
	}
	return sMessageHandler.Forward(window, message, wParam, lParam);
}
