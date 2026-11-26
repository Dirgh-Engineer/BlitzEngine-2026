#include "Precompiled.h"
#include "../Inc/VertexShader.h"
#include "../Inc/GraphicsSystem.h"
#include "../Inc/VertexTypes.h"
#include <vector>
#include <stdexcept>
#include <string>
#include <Windows.h>

using namespace BlitzEngine::Graphics;

VertexShader::~VertexShader() { Terminate(); }

void VertexShader::Initialize(const std::filesystem::path& shaderPath, uint32_t format)
{
    Terminate();
    ID3DBlob* shaderBlob = nullptr;
    ID3DBlob* errorBlob = nullptr;
    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif
    const HRESULT compiled = D3DCompileFromFile(shaderPath.c_str(), nullptr,
        D3D_COMPILE_STANDARD_FILE_INCLUDE, "VS", "vs_5_0", flags, 0, &shaderBlob, &errorBlob);
    if (FAILED(compiled))
    {
        std::string message = "Failed to compile vertex shader";
        if (errorBlob) message += ": " + std::string(static_cast<const char*>(errorBlob->GetBufferPointer()), errorBlob->GetBufferSize());
        message += "\nShader: " + shaderPath.string();
        MessageBoxA(nullptr, message.c_str(), "BlitzEngine shader compilation error", MB_OK | MB_ICONERROR);
        SafeRelease(shaderBlob); SafeRelease(errorBlob);
        throw std::runtime_error(message);
    }
    SafeRelease(errorBlob);
    auto* device = GraphicsSystem::Get()->GetDevice();
    HRESULT hr = device->CreateVertexShader(shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize(), nullptr, &mVertexShader);
    if (FAILED(hr))
    {
        SafeRelease(shaderBlob);
        throw std::runtime_error("Failed to create vertex shader");
    }
    if ((format & 0x01) == 0 || (format & ~0x07u) != 0)
    {
        SafeRelease(shaderBlob);
        Terminate();
        throw std::invalid_argument("Unsupported vertex format");
    }
    std::vector<D3D11_INPUT_ELEMENT_DESC> layout;
    layout.push_back({ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 });
    if (format & 0x02)
        layout.push_back({ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 });
    if (format & 0x04)
        layout.push_back({ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 });
    hr = device->CreateInputLayout(layout.data(), static_cast<UINT>(layout.size()), shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize(), &mInputLayout);
    SafeRelease(shaderBlob);
    if (FAILED(hr))
    {
        Terminate();
        throw std::runtime_error("Failed to create vertex input layout");
    }
}

void VertexShader::Terminate()
{
    SafeRelease(mInputLayout);
    SafeRelease(mVertexShader);
}

void VertexShader::Bind() const
{
    auto* context = GraphicsSystem::Get()->GetContext();
    context->IASetInputLayout(mInputLayout);
    context->VSSetShader(mVertexShader, nullptr, 0);
}
