#include "Precompiled.h"
#include "GraphicsSystem.h"
#include <memory>
#include <stdexcept>
#include <wrl/client.h>

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

namespace
{
    std::unique_ptr<GraphicsSystem> sGraphicsSystem;
    Core::WindowMessageHandler sWindowMessageHandler;

    void CheckGraphicsResult(HRESULT result, const char* message)
    {
        if (FAILED(result))
            throw std::runtime_error(message);
    }
}

LRESULT CALLBACK GraphicsSystem::GraphicsSystemMessageHandler(HWND window, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (sGraphicsSystem && msg == WM_SIZE && wParam != SIZE_MINIMIZED)
    {
        try
        {
            sGraphicsSystem->Resize(LOWORD(lParam), HIWORD(lParam));
        }
        catch (const std::exception& error)
        {
            LOG("GraphicsSystem: %s", error.what());
            PostQuitMessage(1);
        }
    }
    return sWindowMessageHandler.ForwardMessage(window, msg, wParam, lParam);
}

void GraphicsSystem::StaticInitialize(HWND window, bool fullscreen)
{
    if (sGraphicsSystem)
        throw std::logic_error("GraphicsSystem is already initialized");

    auto graphics = std::make_unique<GraphicsSystem>();
    graphics->Initialize(window, fullscreen);
    sGraphicsSystem = std::move(graphics);
    sWindowMessageHandler.Hook(window, GraphicsSystemMessageHandler);
}

void GraphicsSystem::StaticTerminate()
{
    sWindowMessageHandler.Unhook();
    sGraphicsSystem.reset();
}

GraphicsSystem* GraphicsSystem::Get()
{
    return sGraphicsSystem.get();
}

GraphicsSystem::~GraphicsSystem()
{
    Terminate();
}

void GraphicsSystem::Initialize(HWND window, bool fullscreen)
{
    RECT clientRect{};
    if (!GetClientRect(window, &clientRect))
        throw std::runtime_error("GraphicsSystem could not read the client area");

    DXGI_SWAP_CHAIN_DESC swapChainDesc{};
    swapChainDesc.BufferCount = 2;
    swapChainDesc.BufferDesc.Width = clientRect.right - clientRect.left;
    swapChainDesc.BufferDesc.Height = clientRect.bottom - clientRect.top;
    swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferDesc.RefreshRate = { 60, 1 };
    swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.OutputWindow = window;
    swapChainDesc.SampleDesc.Count = 1;
    swapChainDesc.Windowed = !fullscreen;
    swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    const D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0 };
    HRESULT result = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
        featureLevels, ARRAYSIZE(featureLevels), D3D11_SDK_VERSION, &swapChainDesc,
        &mSwapChain, &mD3DDevice, nullptr, &mImmediateContext);
    if (FAILED(result))
    {
        result = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0,
            featureLevels, ARRAYSIZE(featureLevels), D3D11_SDK_VERSION, &swapChainDesc,
            &mSwapChain, &mD3DDevice, nullptr, &mImmediateContext);
    }
    CheckGraphicsResult(result, "GraphicsSystem could not create the device and swap chain");
    CheckGraphicsResult(mSwapChain->GetDesc(&mSwapChainDesc), "GraphicsSystem could not read the swap chain");
    Resize(GetBackBufferWidth(), GetBackBufferHeight());
}

void GraphicsSystem::Terminate()
{
    if (mSwapChain)
        mSwapChain->SetFullscreenState(FALSE, nullptr);
    if (mImmediateContext)
        mImmediateContext->ClearState();

    SafeRelease(mDepthStencilView);
    SafeRelease(mDepthStencilBuffer);
    SafeRelease(mRenderTargetView);
    SafeRelease(mSwapChain);
    SafeRelease(mImmediateContext);
    SafeRelease(mD3DDevice);
}

void GraphicsSystem::BeginRender()
{
    ResetRenderTarget();
    ResetViewport();
    const float rgba[] = { mClearColor.x, mClearColor.y, mClearColor.z, mClearColor.w };
    mImmediateContext->ClearRenderTargetView(mRenderTargetView, rgba);
    mImmediateContext->ClearDepthStencilView(mDepthStencilView, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
}

void GraphicsSystem::EndRender()
{
    CheckGraphicsResult(mSwapChain->Present(mVSync, 0), "GraphicsSystem could not present the frame");
}

void GraphicsSystem::ToggleFullScreen()
{
    BOOL fullscreen = FALSE;
    CheckGraphicsResult(mSwapChain->GetFullscreenState(&fullscreen, nullptr), "GraphicsSystem could not read fullscreen state");
    CheckGraphicsResult(mSwapChain->SetFullscreenState(!fullscreen, nullptr), "GraphicsSystem could not change fullscreen state");
}

void GraphicsSystem::Resize(uint32_t width, uint32_t height)
{
    if (width == 0 || height == 0)
        return;

    mImmediateContext->OMSetRenderTargets(0, nullptr, nullptr);
    SafeRelease(mRenderTargetView);
    SafeRelease(mDepthStencilView);
    SafeRelease(mDepthStencilBuffer);

    if (width != GetBackBufferWidth() || height != GetBackBufferHeight())
    {
        CheckGraphicsResult(mSwapChain->ResizeBuffers(0, 0, 0, DXGI_FORMAT_UNKNOWN, 0),
            "GraphicsSystem could not resize the back buffer");
        CheckGraphicsResult(mSwapChain->GetDesc(&mSwapChainDesc), "GraphicsSystem could not read the resized swap chain");
    }

    Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
    CheckGraphicsResult(mSwapChain->GetBuffer(0, IID_PPV_ARGS(backBuffer.GetAddressOf())),
        "GraphicsSystem could not get the back buffer");
    CheckGraphicsResult(mD3DDevice->CreateRenderTargetView(backBuffer.Get(), nullptr, &mRenderTargetView),
        "GraphicsSystem could not create the render target");

    D3D11_TEXTURE2D_DESC depthDesc{};
    depthDesc.Width = GetBackBufferWidth();
    depthDesc.Height = GetBackBufferHeight();
    depthDesc.MipLevels = 1;
    depthDesc.ArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthDesc.SampleDesc.Count = 1;
    depthDesc.Usage = D3D11_USAGE_DEFAULT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    CheckGraphicsResult(mD3DDevice->CreateTexture2D(&depthDesc, nullptr, &mDepthStencilBuffer),
        "GraphicsSystem could not create the depth buffer");
    CheckGraphicsResult(mD3DDevice->CreateDepthStencilView(mDepthStencilBuffer, nullptr, &mDepthStencilView),
        "GraphicsSystem could not create the depth view");

    mViewport.Width = static_cast<float>(GetBackBufferWidth());
    mViewport.Height = static_cast<float>(GetBackBufferHeight());
    mViewport.MaxDepth = 1.0f;
    ResetRenderTarget();
    ResetViewport();
}

void GraphicsSystem::ResetRenderTarget()
{
    mImmediateContext->OMSetRenderTargets(1, &mRenderTargetView, mDepthStencilView);
}

void GraphicsSystem::ResetViewport()
{
    mImmediateContext->RSSetViewports(1, &mViewport);
}

void GraphicsSystem::SetClearColor(const Color& color)
{
    mClearColor = color;
}

void GraphicsSystem::SetVSync(bool vSync)
{
    mVSync = vSync ? 1 : 0;
}

uint32_t GraphicsSystem::GetBackBufferWidth() const
{
    return mSwapChainDesc.BufferDesc.Width;
}

uint32_t GraphicsSystem::GetBackBufferHeight() const
{
    return mSwapChainDesc.BufferDesc.Height;
}

float GraphicsSystem::GetBackBufferAspectRatio() const
{
    return static_cast<float>(GetBackBufferWidth()) / static_cast<float>(GetBackBufferHeight());
}

ID3D11Device* GraphicsSystem::GetDevice()
{
    return mD3DDevice;
}

ID3D11DeviceContext* GraphicsSystem::GetContext()
{
    return mImmediateContext;
}
