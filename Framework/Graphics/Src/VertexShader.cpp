#include "Precompiled.h"
#include "VertexShader.h"
#include "GraphicsSystem.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

namespace
{
	// Compiles one entry point of an .fx file. Returns null (and logs the compiler output) on failure.
	// The caller owns the returned blob.
	ID3DBlob* CompileShaderFile(const std::filesystem::path& path, const char* entryPoint, const char* target)
	{
		UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#if defined(_DEBUG)
		flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#else
		flags |= D3DCOMPILE_OPTIMIZATION_LEVEL3;
#endif

		ID3DBlob* code = nullptr;
		ID3DBlob* errors = nullptr;
		const HRESULT hr = D3DCompileFromFile(
			path.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE,
			entryPoint, target, flags, 0, &code, &errors);

		if (errors != nullptr)
		{
			LOG("%s", static_cast<const char*>(errors->GetBufferPointer()));
			errors->Release();
		}
		if (FAILED(hr))
		{
			LOG("Shader: could not compile %s (%s)", path.string().c_str(), entryPoint);
			ASSERT(false, "Shader: compile failed, check the working directory and the .fx file");
			if (code != nullptr)
			{
				code->Release();
			}
			return nullptr;
		}
		return code;
	}

	std::vector<D3D11_INPUT_ELEMENT_DESC> BuildInputLayout(uint32_t format)
	{
		std::vector<D3D11_INPUT_ELEMENT_DESC> layout;
		const auto add = [&layout](const char* semantic, DXGI_FORMAT type)
		{
			layout.push_back({ semantic, 0, type, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 });
		};
		if (format & VE_Position) add("POSITION", DXGI_FORMAT_R32G32B32_FLOAT);
		if (format & VE_Normal) add("NORMAL", DXGI_FORMAT_R32G32B32_FLOAT);
		if (format & VE_Tangent) add("TANGENT", DXGI_FORMAT_R32G32B32_FLOAT);
		if (format & VE_Color) add("COLOR", DXGI_FORMAT_R32G32B32A32_FLOAT);
		if (format & VE_TexCoord) add("TEXCOORD", DXGI_FORMAT_R32G32_FLOAT);
		if (format & VE_BlendIndex) add("BLENDINDICES", DXGI_FORMAT_R32G32B32A32_SINT);
		if (format & VE_BlendWeight) add("BLENDWEIGHT", DXGI_FORMAT_R32G32B32A32_FLOAT);
		return layout;
	}
}

void VertexShader::Initialize(const std::filesystem::path& shaderPath, uint32_t vertexFormat)
{
	ID3DBlob* code = CompileShaderFile(shaderPath, "VS", "vs_5_0");
	if (code == nullptr)
	{
		return;
	}

	ID3D11Device* device = GraphicsSystem::Get()->GetDevice();

	HRESULT hr = device->CreateVertexShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, &mShader);
	ASSERT(SUCCEEDED(hr), "VertexShader: failed to create the shader");

	const std::vector<D3D11_INPUT_ELEMENT_DESC> layout = BuildInputLayout(vertexFormat);
	hr = device->CreateInputLayout(
		layout.data(), static_cast<UINT>(layout.size()),
		code->GetBufferPointer(), code->GetBufferSize(), &mInputLayout);
	ASSERT(SUCCEEDED(hr), "VertexShader: the vertex format does not match the shader input");

	code->Release();
}

void VertexShader::Terminate()
{
	SafeRelease(mInputLayout);
	SafeRelease(mShader);
}

void VertexShader::Bind() const
{
	ID3D11DeviceContext* context = GraphicsSystem::Get()->GetContext();
	context->VSSetShader(mShader, nullptr, 0);
	context->IASetInputLayout(mInputLayout);
}
