#pragma once

#include "Common.h"
#include "Color.h"

namespace BlitzEngine::Graphics
{
	class GraphicsSystem final
	{
	public:
		static void StaticInitialize(HWND window, bool fullscreen);
		static void StaticTerminate();
		static GraphicsSystem* Get();

		GraphicsSystem() = default;
		~GraphicsSystem();

		GraphicsSystem(const GraphicsSystem&) = delete;
		GraphicsSystem(GraphicsSystem&&) = delete;
		GraphicsSystem& operator=(const GraphicsSystem&) = delete;
		GraphicsSystem& operator=(GraphicsSystem&&) = delete;

		void Initialize(HWND window, bool fullscreen);
		void Terminate();

		void BeginRender();
		void EndRender();

		void ToggleFullScreen();
		void Resize(uint32_t width, uint32_t height);
		void ResetRenderTarget();	// draw to the back buffer again
		void ResetViewport();		// cover the whole back buffer again

		void SetClearColor(const Color& color) { mClearColor = color; }
		void SetVSync(bool vSync) { mVSync = vSync ? 1 : 0; }

		uint32_t GetBackBufferWidth() const { return mWidth; }
		uint32_t GetBackBufferHeight() const { return mHeight; }
		float GetBackBufferAspectRatio() const { return static_cast<float>(mWidth) / static_cast<float>(mHeight); }

		ID3D11Device* GetDevice() const { return mDevice; }
		ID3D11DeviceContext* GetContext() const { return mContext; }

	private:
		static LRESULT CALLBACK GraphicsSystemMessageHandler(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

		void CreateBackBufferViews();

		ID3D11Device* mDevice = nullptr;
		ID3D11DeviceContext* mContext = nullptr;
		IDXGISwapChain* mSwapChain = nullptr;

		ID3D11RenderTargetView* mRenderTargetView = nullptr;
		ID3D11Texture2D* mDepthBuffer = nullptr;
		ID3D11DepthStencilView* mDepthView = nullptr;

		D3D11_VIEWPORT mViewport{};
		uint32_t mWidth = 0;
		uint32_t mHeight = 0;

		Color mClearColor = Colors::Black;
		UINT mVSync = 1;
	};
}
