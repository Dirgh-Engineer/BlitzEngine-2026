#include "Precompiled.h"
#include "../Inc/ConstantBuffer.h"
#include "../Inc/GraphicsSystem.h"
#include <stdexcept>

using namespace BlitzEngine::Graphics;

ConstantBuffer::~ConstantBuffer() { Terminate(); }

void ConstantBuffer::Initialize(uint32_t bufferSize)
{
    if (bufferSize == 0 || (bufferSize % 16) != 0)
        throw std::invalid_argument("Constant buffer size must be a nonzero multiple of 16");
    Terminate();
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = bufferSize;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    const HRESULT hr = GraphicsSystem::Get()->GetDevice()->CreateBuffer(&desc, nullptr, &mConstantBuffer);
    if (FAILED(hr)) throw std::runtime_error("Failed to create constant buffer");
}

void ConstantBuffer::Terminate() { SafeRelease(mConstantBuffer); }

void ConstantBuffer::Update(const void* data) const
{
    if (!mConstantBuffer || !data) throw std::invalid_argument("Constant buffer not initialized or data null");
    GraphicsSystem::Get()->GetContext()->UpdateSubresource(mConstantBuffer, 0, nullptr, data, 0, 0);
}

void ConstantBuffer::BindVS(uint32_t slot) const
{
    GraphicsSystem::Get()->GetContext()->VSSetConstantBuffers(slot, 1, &mConstantBuffer);
}

void ConstantBuffer::BindPS(uint32_t slot) const
{
    GraphicsSystem::Get()->GetContext()->PSSetConstantBuffers(slot, 1, &mConstantBuffer);
}
