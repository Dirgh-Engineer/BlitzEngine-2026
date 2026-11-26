#include "Precompiled.h"
#include "../Inc/MeshBuffer.h"
#include "../Inc/GraphicsSystem.h"
#include <stdexcept>

using namespace BlitzEngine::Graphics;

MeshBuffer::~MeshBuffer() { Terminate(); }

void MeshBuffer::Initialize(const void* vertices, uint32_t vertexSize, uint32_t vertexCount)
{
    if (!vertices || vertexSize == 0 || vertexCount == 0 || vertexCount > UINT32_MAX / vertexSize)
        throw std::invalid_argument("Invalid mesh vertex data");
    Terminate();
    mVertexSize = vertexSize;
    mVertexCount = vertexCount;

    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = vertexSize * vertexCount;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA initial{};
    initial.pSysMem = vertices;
    const HRESULT hr = GraphicsSystem::Get()->GetDevice()->CreateBuffer(&desc, &initial, &mVertexBuffer);
    if (FAILED(hr))
    {
        Terminate();
        throw std::runtime_error("Failed to create vertex buffer");
    }
}

void MeshBuffer::Initialize(const void* vertices, uint32_t vertexSize, uint32_t vertexCount,
    const uint32_t* indices, uint32_t indexCount)
{
    if (!indices || indexCount == 0 || indexCount % 3 != 0
        || indexCount > UINT32_MAX / sizeof(uint32_t))
        throw std::invalid_argument("Invalid mesh index data");
    for (uint32_t i = 0; i < indexCount; ++i)
    {
        if (indices[i] >= vertexCount)
            throw std::invalid_argument("Mesh index is outside the vertex buffer");
    }

    Initialize(vertices, vertexSize, vertexCount);
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = indexCount * sizeof(uint32_t);
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    D3D11_SUBRESOURCE_DATA initial{};
    initial.pSysMem = indices;
    const HRESULT hr = GraphicsSystem::Get()->GetDevice()->CreateBuffer(&desc, &initial, &mIndexBuffer);
    if (FAILED(hr))
    {
        Terminate();
        throw std::runtime_error("Failed to create index buffer");
    }
    mIndexCount = indexCount;
}

void MeshBuffer::Terminate()
{
    SafeRelease(mIndexBuffer);
    SafeRelease(mVertexBuffer);
    mIndexCount = 0;
    mVertexSize = 0;
    mVertexCount = 0;
}

void MeshBuffer::Render() const
{
    if (!mVertexBuffer) return;
    auto* context = GraphicsSystem::Get()->GetContext();
    const UINT offset = 0;
    context->IASetVertexBuffers(0, 1, &mVertexBuffer, &mVertexSize, &offset);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    if (mIndexBuffer)
    {
        context->IASetIndexBuffer(mIndexBuffer, DXGI_FORMAT_R32_UINT, 0);
        context->DrawIndexed(mIndexCount, 0, 0);
    }
    else
    {
        context->Draw(mVertexCount, 0);
    }
}
