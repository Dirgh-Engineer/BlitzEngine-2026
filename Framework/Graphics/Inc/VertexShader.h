#pragma once
#include "Common.h"
#include <filesystem>
#include <cstdint>

namespace BlitzEngine::Graphics
{
    class VertexShader final
    {
    public:
        VertexShader() = default;
        ~VertexShader();
        VertexShader(const VertexShader&) = delete;
        VertexShader& operator=(const VertexShader&) = delete;

        void Initialize(const std::filesystem::path& shaderPath, uint32_t format);
        void Terminate();
        void Bind() const;

    private:
        ID3D11VertexShader* mVertexShader = nullptr;
        ID3D11InputLayout* mInputLayout = nullptr;
    };
}
