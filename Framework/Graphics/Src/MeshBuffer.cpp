#include "Precompiled.h"
#include "MeshBuffer.h"
#include "GraphicsSystem.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

MeshBuffer::~MeshBuffer()
{
	ASSERT(mVertexBuffer == nullptr && mIndexBuffer == nullptr, "MeshBuffer: Terminate must be called first");
}

void MeshBuffer::Initialize(const void* vertices, uint32_t vertexSize, uint32_t vertexCount)
{
	CreateVertexBuffer(vertices, vertexSize, vertexCount);
}

void MeshBuffer::Initialize(const void* vertices, uint32_t vertexSize, uint32_t vertexCount, const void* indices, uint32_t indexCount)
{
	CreateVertexBuffer(vertices, vertexSize, vertexCount);
	CreateIndexBuffer(indices, indexCount);
}

void MeshBuffer::Initialize(const void* vertices, uint32_t vertexSize, uint32_t maxVertexCount, bool dynamic)
{
	mDynamic = dynamic;
	CreateVertexBuffer(vertices, vertexSize, maxVertexCount);
}

void MeshBuffer::Update(const void* vertices, uint32_t vertexCount)
{
	ASSERT(mDynamic, "MeshBuffer: only a dynamic buffer can be updated");
	ASSERT(vertexCount <= mMaxVertexCount, "MeshBuffer: too many vertices for this buffer");
	if (!mDynamic || vertexCount > mMaxVertexCount)
	{
		return;
	}

	ID3D11DeviceContext* context = GraphicsSystem::Get()->GetContext();
	D3D11_MAPPED_SUBRESOURCE mapped{};
	const HRESULT hr = context->Map(mVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
	ASSERT(SUCCEEDED(hr), "MeshBuffer: failed to map the vertex buffer");
	if (SUCCEEDED(hr))
	{
		memcpy(mapped.pData, vertices, static_cast<size_t>(mVertexSize) * vertexCount);
		context->Unmap(mVertexBuffer, 0);
		mVertexCount = vertexCount;
	}
}

void MeshBuffer::Terminate()
{
	SafeRelease(mIndexBuffer);
	SafeRelease(mVertexBuffer);
	mIndexCount = 0;
	mVertexCount = 0;
	mMaxVertexCount = 0;
	mDynamic = false;
}

void MeshBuffer::SetTopology(Topology topology)
{
	switch (topology)
	{
	case Topology::Points: mTopology = D3D11_PRIMITIVE_TOPOLOGY_POINTLIST; break;
	case Topology::Lines: mTopology = D3D11_PRIMITIVE_TOPOLOGY_LINELIST; break;
	case Topology::Triangles: mTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST; break;
	}
}

void MeshBuffer::Render() const
{
	ID3D11DeviceContext* context = GraphicsSystem::Get()->GetContext();
	context->IASetPrimitiveTopology(mTopology);

	const UINT stride = mVertexSize;
	const UINT offset = 0;
	context->IASetVertexBuffers(0, 1, &mVertexBuffer, &stride, &offset);

	if (mIndexBuffer != nullptr)
	{
		context->IASetIndexBuffer(mIndexBuffer, DXGI_FORMAT_R32_UINT, 0);
		context->DrawIndexed(mIndexCount, 0, 0);
	}
	else
	{
		context->Draw(mVertexCount, 0);
	}
}

void MeshBuffer::CreateVertexBuffer(const void* vertices, uint32_t vertexSize, uint32_t vertexCount)
{
	mVertexSize = vertexSize;
	mMaxVertexCount = vertexCount;
	mVertexCount = mDynamic ? 0 : vertexCount;

	D3D11_BUFFER_DESC desc{};
	desc.ByteWidth = vertexSize * vertexCount;
	desc.Usage = mDynamic ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	desc.CPUAccessFlags = mDynamic ? D3D11_CPU_ACCESS_WRITE : 0;

	D3D11_SUBRESOURCE_DATA data{};
	data.pSysMem = vertices;

	const HRESULT hr = GraphicsSystem::Get()->GetDevice()->CreateBuffer(&desc, (vertices != nullptr) ? &data : nullptr, &mVertexBuffer);
	ASSERT(SUCCEEDED(hr), "MeshBuffer: failed to create the vertex buffer");
}

void MeshBuffer::CreateIndexBuffer(const void* indices, uint32_t indexCount)
{
	if (indexCount == 0)
	{
		return;
	}
	mIndexCount = indexCount;

	D3D11_BUFFER_DESC desc{};
	desc.ByteWidth = indexCount * static_cast<uint32_t>(sizeof(uint32_t));
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_INDEX_BUFFER;

	D3D11_SUBRESOURCE_DATA data{};
	data.pSysMem = indices;

	const HRESULT hr = GraphicsSystem::Get()->GetDevice()->CreateBuffer(&desc, &data, &mIndexBuffer);
	ASSERT(SUCCEEDED(hr), "MeshBuffer: failed to create the index buffer");
}
