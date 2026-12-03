#pragma once

#include "Camera.h"
#include "ConstantBuffer.h"
#include "PixelShader.h"
#include "VertexShader.h"
#include "VertexTypes.h"
#include <filesystem>
#include <vector>
#include <wrl/client.h>

namespace BlitzEngine::Graphics
{
    class SimpleDraw final
    {
    public:
        void Initialize(const std::filesystem::path& shaderPath);
        void Terminate();
        void Render(const Camera& camera, float horizontalOffset = 0.0f);

        void AddLine(Math::Vector3 a, Math::Vector3 b, Color color);
        void AddFace(Math::Vector3 a, Math::Vector3 b, Math::Vector3 c, Color color);
        void AddAABB(Math::Vector3 min, Math::Vector3 max, Color color);
        void AddFilledAABB(Math::Vector3 min, Math::Vector3 max, Color color);
        void AddSphere(int slices, int rings, float radius, Color color, Math::Vector3 origin);
        void AddGroundPlane(float size, Color color);
        void AddGroundCircle(int slices, float radius, Color color, Math::Vector3 origin);
        void AddTransform(const DirectX::XMMATRIX& transform, float axisLength, Color color);

    private:
        static constexpr uint32_t MaxVertices = 16384;
        void DrawBatch(const std::vector<VertexPC>& vertices, D3D11_PRIMITIVE_TOPOLOGY topology);

        std::vector<VertexPC> mFaces;
        std::vector<VertexPC> mLines;
        Microsoft::WRL::ComPtr<ID3D11Buffer> mVertexBuffer;
        Microsoft::WRL::ComPtr<ID3D11BlendState> mBlendState;
        VertexShader mVertexShader;
        PixelShader mPixelShader;
        TypedConstantBuffer<DirectX::XMFLOAT4X4> mTransform;
    };
}
