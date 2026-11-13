#pragma once
#include "Common.h"
#include <cstdint>

namespace BlitzEngine::Graphics
{
    class ConstantBuffer
    {
    public:
        ConstantBuffer() = default;
        virtual ~ConstantBuffer();
        ConstantBuffer(const ConstantBuffer&) = delete;
        ConstantBuffer& operator=(const ConstantBuffer&) = delete;

        void Initialize(uint32_t bufferSize);
        void Terminate();
        void Update(const void* data) const;
        void BindVS(uint32_t slot) const;
        void BindPS(uint32_t slot) const;

    private:
        ID3D11Buffer* mConstantBuffer = nullptr;
    };

    template<class T>
    class TypedConstantBuffer final : public ConstantBuffer
    {
    public:
        void Initialize() { ConstantBuffer::Initialize(sizeof(T)); }
        void Update(const T& data) const { ConstantBuffer::Update(&data); }
    };
}
