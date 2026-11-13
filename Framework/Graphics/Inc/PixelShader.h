#pragma once
#include "Common.h"
#include <filesystem>

namespace BlitzEngine::Graphics
{
    class PixelShader final
    {
    public:
        PixelShader() = default;
        ~PixelShader();
        PixelShader(const PixelShader&) = delete;
        PixelShader& operator=(const PixelShader&) = delete;

        void Initialize(const std::filesystem::path& shaderPath);
        void Terminate();
        void Bind() const;

    private:
        ID3D11PixelShader* mPixelShader = nullptr;
    };
}
