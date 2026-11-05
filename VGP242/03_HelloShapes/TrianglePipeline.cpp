#include "TrianglePipeline.h"
#include <stdexcept>

using BlitzEngine::Graphics::GraphicsSystem;
using Microsoft::WRL::ComPtr;

namespace
{
    void Check(HRESULT result, const char* message)
    {
        if (FAILED(result))
            throw std::runtime_error(message);
    }

    ComPtr<ID3DBlob> Compile(const std::filesystem::path& file, const char* entry, const char* profile)
    {
        ComPtr<ID3DBlob> bytecode;
        ComPtr<ID3DBlob> diagnostics;
        UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
        flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif
        const auto result = D3DCompileFromFile(file.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE,
            entry, profile, flags, 0, bytecode.GetAddressOf(), diagnostics.GetAddressOf());
        if (FAILED(result))
        {
            std::string error = "Failed to compile " + file.string() + " (" + entry + ")";
            if (diagnostics)
                error += std::string(": ") + static_cast<const char*>(diagnostics->GetBufferPointer());
            throw std::runtime_error(error);
        }
        return bytecode;
    }
}

void TrianglePipeline::Initialize(const wchar_t* shaderName, const void* vertices, UINT stride, UINT count,
    const D3D11_INPUT_ELEMENT_DESC* elements, UINT elementCount)
{
    auto* device = GraphicsSystem::Get()->GetDevice();
    D3D11_BUFFER_DESC bufferDesc{};
    bufferDesc.ByteWidth = count * stride;
    bufferDesc.Usage = D3D11_USAGE_DEFAULT;
    bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA data{};
    data.pSysMem = vertices;

    ComPtr<ID3D11Buffer> vertexBuffer;
    Check(device->CreateBuffer(&bufferDesc, &data, vertexBuffer.GetAddressOf()), "Failed to create vertex buffer");

    std::wstring executable(32768, L'\0');
    const auto length = GetModuleFileNameW(nullptr, executable.data(), static_cast<DWORD>(executable.size()));
    if (length == 0 || length >= executable.size())
        throw std::runtime_error("Failed to locate the Hello Shapes executable");
    executable.resize(length);
    const auto shaderFile = std::filesystem::path(executable).parent_path() / L"Assets" / L"Shaders" / shaderName;

    auto vertexCode = Compile(shaderFile, "VS", "vs_5_0");
    auto pixelCode = Compile(shaderFile, "PS", "ps_5_0");
    ComPtr<ID3D11VertexShader> vertexShader;
    ComPtr<ID3D11PixelShader> pixelShader;
    ComPtr<ID3D11InputLayout> inputLayout;
    Check(device->CreateVertexShader(vertexCode->GetBufferPointer(), vertexCode->GetBufferSize(),
        nullptr, vertexShader.GetAddressOf()), "Failed to create vertex shader");
    Check(device->CreateInputLayout(elements, elementCount, vertexCode->GetBufferPointer(),
        vertexCode->GetBufferSize(), inputLayout.GetAddressOf()), "Failed to create input layout");
    Check(device->CreatePixelShader(pixelCode->GetBufferPointer(), pixelCode->GetBufferSize(),
        nullptr, pixelShader.GetAddressOf()), "Failed to create pixel shader");

    mVertexBuffer = std::move(vertexBuffer);
    mVertexShader = std::move(vertexShader);
    mPixelShader = std::move(pixelShader);
    mInputLayout = std::move(inputLayout);
    mStride = stride;
    mVertexCount = count;
}

void TrianglePipeline::Render() const
{
    auto* context = GraphicsSystem::Get()->GetContext();
    context->VSSetShader(mVertexShader.Get(), nullptr, 0);
    context->IASetInputLayout(mInputLayout.Get());
    context->PSSetShader(mPixelShader.Get(), nullptr, 0);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    const UINT offset = 0;
    context->IASetVertexBuffers(0, 1, mVertexBuffer.GetAddressOf(), &mStride, &offset);
    context->Draw(mVertexCount, 0);
}

void TrianglePipeline::Terminate()
{
    GraphicsSystem::Get()->GetContext()->ClearState();
    mInputLayout.Reset();
    mPixelShader.Reset();
    mVertexShader.Reset();
    mVertexBuffer.Reset();
}
