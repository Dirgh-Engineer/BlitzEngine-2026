#pragma once

#include "Common.h"

namespace BlitzEngine::Graphics
{
	class ConstantBuffer
	{
	public:
		ConstantBuffer() = default;
		~ConstantBuffer();

		ConstantBuffer(const ConstantBuffer&) = delete;
		ConstantBuffer& operator=(const ConstantBuffer&) = delete;

		// size in bytes, must be a multiple of 16
		void Initialize(uint32_t size);
		void Terminate();

		void Update(const void* data) const;
		void BindVS(uint32_t slot) const;
		void BindPS(uint32_t slot) const;

	private:
		ID3D11Buffer* mBuffer = nullptr;
	};
}
