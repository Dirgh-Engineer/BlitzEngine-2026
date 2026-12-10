#pragma once

#include "Common.h"

namespace BlitzEngine::Graphics
{
	// GPU vertex buffer (and optional index buffer) for one mesh
	class MeshBuffer final
	{
	public:
		enum class Topology { Points, Lines, Triangles };

		MeshBuffer() = default;
		~MeshBuffer();

		MeshBuffer(const MeshBuffer&) = delete;
		MeshBuffer& operator=(const MeshBuffer&) = delete;

		template <class MeshType>
		void Initialize(const MeshType& mesh)
		{
			Initialize(
				mesh.vertices.data(), static_cast<uint32_t>(sizeof(typename MeshType::VertexType)), static_cast<uint32_t>(mesh.vertices.size()),
				mesh.indices.data(), static_cast<uint32_t>(mesh.indices.size()));
		}

		void Initialize(const void* vertices, uint32_t vertexSize, uint32_t vertexCount);
		void Initialize(const void* vertices, uint32_t vertexSize, uint32_t vertexCount, const void* indices, uint32_t indexCount);
		// room for up to maxVertexCount vertices that can be rewritten every frame with Update
		void Initialize(const void* vertices, uint32_t vertexSize, uint32_t maxVertexCount, bool dynamic);
		// replaces the contents of a dynamic buffer; vertexCount must not exceed the maximum
		void Update(const void* vertices, uint32_t vertexCount);
		void Terminate();

		void SetTopology(Topology topology);
		void Render() const;

	private:
		void CreateVertexBuffer(const void* vertices, uint32_t vertexSize, uint32_t vertexCount);
		void CreateIndexBuffer(const void* indices, uint32_t indexCount);

		ID3D11Buffer* mVertexBuffer = nullptr;
		ID3D11Buffer* mIndexBuffer = nullptr;
		D3D11_PRIMITIVE_TOPOLOGY mTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

		uint32_t mVertexSize = 0;
		uint32_t mVertexCount = 0;
		uint32_t mMaxVertexCount = 0;
		bool mDynamic = false;
		uint32_t mIndexCount = 0;
	};
}
