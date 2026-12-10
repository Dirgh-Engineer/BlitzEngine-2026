#pragma once

#include "Common.h"

namespace BlitzEngine::Graphics
{
	class PixelShader final
	{
	public:
		// compiles the "PS" entry point of the file
		void Initialize(const std::filesystem::path& shaderPath);
		void Terminate();

		void Bind() const;

	private:
		ID3D11PixelShader* mShader = nullptr;
	};
}
