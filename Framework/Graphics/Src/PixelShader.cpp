#include "Precompiled.h"
#include "PixelShader.h"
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
}


void PixelShader::Initialize(const std::filesystem::path& shaderPath)
{
	ID3DBlob* code = CompileShaderFile(shaderPath, "PS", "ps_5_0");
	if (code == nullptr)
	{
		return;
	}

	const HRESULT hr = GraphicsSystem::Get()->GetDevice()->CreatePixelShader(
		code->GetBufferPointer(), code->GetBufferSize(), nullptr, &mShader);
	ASSERT(SUCCEEDED(hr), "PixelShader: failed to create the shader");

	code->Release();
}

void PixelShader::Terminate()
{
	SafeRelease(mShader);
}

void PixelShader::Bind() const
{
	GraphicsSystem::Get()->GetContext()->PSSetShader(mShader, nullptr, 0);
}
