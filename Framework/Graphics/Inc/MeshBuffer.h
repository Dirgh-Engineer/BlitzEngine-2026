#pragma once
#include "Common.h"
#include <cstdint>

namespace BlitzEngine::Graphics
{
    class MeshBuffer final
    {
    public:
        MeshBuffer() = default;
        ~MeshBuffer();
        MeshBuffer(const MeshBuffer&) = delete;
        MeshBuffer& operator=(const MeshBuffer&) = delete;

        void Initialize(const void* vertices, uint32_t vertexSize, uint32_t vertexCount);
        void Initialize(const void* vertices, uint32_t vertexSize, uint32_t vertexCount,
            const uint32_t* indices, uint32_t indexCount);
        void Terminate();
        void Render() const;

    private:
        ID3D11Buffer* mVertexBuffer = nullptr;
        ID3D11Buffer* mIndexBuffer = nullptr;
        uint32_t mIndexCount = 0;
        uint32_t mVertexSize = 0;
        uint32_t mVertexCount = 0;
    };
}
