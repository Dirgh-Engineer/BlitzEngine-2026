#include "Precompiled.h"
#include "ConstantBuffer.h"
#include "GraphicsSystem.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

ConstantBuffer::~ConstantBuffer()
{
	ASSERT(mBuffer == nullptr, "ConstantBuffer: Terminate must be called first");
}

void ConstantBuffer::Initialize(uint32_t size)
{
	D3D11_BUFFER_DESC desc{};
	desc.ByteWidth = size;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

	const HRESULT hr = GraphicsSystem::Get()->GetDevice()->CreateBuffer(&desc, nullptr, &mBuffer);
	ASSERT(SUCCEEDED(hr), "ConstantBuffer: failed to create the buffer");
}

void ConstantBuffer::Terminate()
{
	SafeRelease(mBuffer);
}

void ConstantBuffer::Update(const void* data) const
{
	GraphicsSystem::Get()->GetContext()->UpdateSubresource(mBuffer, 0, nullptr, data, 0, 0);
}

void ConstantBuffer::BindVS(uint32_t slot) const
{
	GraphicsSystem::Get()->GetContext()->VSSetConstantBuffers(slot, 1, &mBuffer);
}

void ConstantBuffer::BindPS(uint32_t slot) const
{
	GraphicsSystem::Get()->GetContext()->PSSetConstantBuffers(slot, 1, &mBuffer);
}
