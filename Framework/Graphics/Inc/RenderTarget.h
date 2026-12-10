#pragma once

#include "Color.h"
#include "Texture.h"

namespace BlitzEngine::Graphics
{
	// An off-screen color + depth surface. Draw into it between BeginRender and EndRender,
	// then sample the result like any texture with BindPS.
	class RenderTarget : public Texture
	{
	public:
		enum class Format
		{
			RGBA_U8,
			RGBA_F32
		};

		RenderTarget() = default;
		~RenderTarget() override;

		void Initialize(const std::filesystem::path& fileName) override;	// files are not supported
		void Initialize(uint32_t width, uint32_t height, Format format);
		void Terminate() override;

		void BeginRender(const Color& clearColor = Colors::Black);
		void EndRender();

	private:
		ID3D11RenderTargetView* mRenderTargetView = nullptr;
		ID3D11DepthStencilView* mDepthStencilView = nullptr;
		D3D11_VIEWPORT mViewport{};

		// what was bound before BeginRender, restored by EndRender
		ID3D11RenderTargetView* mPreviousRenderTarget = nullptr;
		ID3D11DepthStencilView* mPreviousDepthStencil = nullptr;
		D3D11_VIEWPORT mPreviousViewport{};
	};
}
