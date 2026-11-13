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
        void Terminate();
        void Render() const;

    private:
        ID3D11Buffer* mVertexBuffer = nullptr;
        uint32_t mVertexSize = 0;
        uint32_t mVertexCount = 0;
    };
}
