#pragma once
#include <BlitzEngine/Inc/BlitzEngine.h>
#include <DirectXMath.h>
#include <vector>

// Neon HelloCube: the visible solid remains exactly 12 triangles / 36 vertices.
class CubeState final : public BlitzEngine::AppState
{
public:
    void Initialize() override;
    void Terminate() override;
    void Update(float deltaTime) override;
    void Render() override;

private:
    // 64-byte world-view-projection + 16-byte shader effects = 80-byte constant buffer.
    struct alignas(16) TransformData
    {
        DirectX::XMFLOAT4X4 worldViewProjection;
        DirectX::XMFLOAT4 effects;  // x=time, y=edge width, z=intensity, w=unused
    };
    static_assert(sizeof(TransformData) % 16 == 0, "D3D constant buffers must be 16-byte aligned");

    std::vector<BlitzEngine::Graphics::VertexPC> mVertices;
    BlitzEngine::Graphics::MeshBuffer mMesh;
    BlitzEngine::Graphics::VertexShader mVertexShader;
    BlitzEngine::Graphics::PixelShader mPixelShader;
    BlitzEngine::Graphics::TypedConstantBuffer<TransformData> mTransformBuffer;
    BlitzEngine::Graphics::Camera mCamera;
    float mElapsed = 0.0f;
    float mRotation = 0.0f;
    bool mAutoRotate = true;
};
