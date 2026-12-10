#pragma once

#include "VertexTypes.h"

namespace BlitzEngine::Graphics
{
	class VertexShader final
	{
	public:
		// compiles the "VS" entry point of the file; the vertex type decides the input layout
		template <class VertexType>
		void Initialize(const std::filesystem::path& shaderPath)
		{
			Initialize(shaderPath, VertexType::Format);
		}
		void Initialize(const std::filesystem::path& shaderPath, uint32_t vertexFormat);
		void Terminate();

		void Bind() const;

	private:
		ID3D11VertexShader* mShader = nullptr;
		ID3D11InputLayout* mInputLayout = nullptr;
	};
}
