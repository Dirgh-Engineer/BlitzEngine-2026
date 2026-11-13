#include "Precompiled.h"
#include "../Inc/PixelShader.h"
#include "../Inc/GraphicsSystem.h"
#include <stdexcept>
#include <string>
#include <Windows.h>

using namespace BlitzEngine::Graphics;

PixelShader::~PixelShader() { Terminate(); }

void PixelShader::Initialize(const std::filesystem::path& shaderPath)
{
    Terminate();
    ID3DBlob* shaderBlob = nullptr;
    ID3DBlob* errorBlob = nullptr;
    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif
    const HRESULT hr = D3DCompileFromFile(shaderPath.c_str(), nullptr,
        D3D_COMPILE_STANDARD_FILE_INCLUDE, "PS", "ps_5_0", flags, 0, &shaderBlob, &errorBlob);
    if (FAILED(hr))
    {
        std::string message = "Failed to compile pixel shader";
        if (errorBlob) message += ": " + std::string(static_cast<const char*>(errorBlob->GetBufferPointer()), errorBlob->GetBufferSize());
        message += "\nShader: " + shaderPath.string();
        MessageBoxA(nullptr, message.c_str(), "BlitzEngine shader compilation error", MB_OK | MB_ICONERROR);
        SafeRelease(shaderBlob); SafeRelease(errorBlob);
        throw std::runtime_error(message);
    }
    SafeRelease(errorBlob);
    const HRESULT create = GraphicsSystem::Get()->GetDevice()->CreatePixelShader(shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize(), nullptr, &mPixelShader);
    SafeRelease(shaderBlob);
    if (FAILED(create)) throw std::runtime_error("Failed to create pixel shader");
}

void PixelShader::Terminate() { SafeRelease(mPixelShader); }

void PixelShader::Bind() const
{
    GraphicsSystem::Get()->GetContext()->PSSetShader(mPixelShader, nullptr, 0);
}
