#pragma once

#include "Common.h"

namespace BlitzEngine::Graphics
{
	// An image file (jpg, png, bmp, ...) uploaded to the GPU with a full mip chain.
	class Texture
	{
	public:
		static void UnbindPS(uint32_t slot);

		Texture() = default;
		virtual ~Texture();

		Texture(const Texture&) = delete;
		Texture& operator=(const Texture&) = delete;
		Texture(Texture&& rhs) noexcept;
		Texture& operator=(Texture&& rhs) noexcept;

		virtual void Initialize(const std::filesystem::path& fileName);
		virtual void Terminate();

		void BindVS(uint32_t slot) const;
		void BindPS(uint32_t slot) const;

		void* GetRawData() const;

	protected:
		ID3D11ShaderResourceView* mShaderResourceView = nullptr;
	};
}
