#pragma once
#include <BlitzEngine/Inc/BlitzEngine.h>
#include <DirectXMath.h>
#include <array>
#include <wrl/client.h>

class MeshBuilderState final : public BlitzEngine::AppState
{
public:
    void Initialize() override;
    void Terminate() override;
    void Update(float deltaTime) override;
    void Render() override;

private:
    struct alignas(16) TransformData
    {
        DirectX::XMFLOAT4X4 worldViewProjection;
        DirectX::XMFLOAT4 effects;  // x=time, y=edge width, z=intensity, w=material
        DirectX::XMFLOAT4X4 worldView;
        DirectX::XMFLOAT4 viewport;
    };
    static_assert(sizeof(TransformData) % 16 == 0, "D3D constant buffers must be 16-byte aligned");

    std::array<BlitzEngine::Graphics::MeshBuffer, 7> mMeshes;
    std::array<BlitzEngine::Graphics::MeshBuffer, 9> mTexturedMeshes;
    std::array<Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>, 9> mTextures;
    Microsoft::WRL::ComPtr<ID3D11SamplerState> mSampler;
    BlitzEngine::Graphics::VertexShader mTextureVertexShader;
    BlitzEngine::Graphics::PixelShader mTexturePixelShader;
    bool mUseTexture = true;
    std::size_t mSelectedMesh = 0;
    BlitzEngine::Graphics::VertexShader mVertexShader;
    BlitzEngine::Graphics::PixelShader mPixelShader;
    BlitzEngine::Graphics::TypedConstantBuffer<TransformData> mTransformBuffer;
    BlitzEngine::Graphics::Camera mCamera;
    float mElapsed = 0.0f;
    float mRotation = 0.0f;
    bool mAutoRotate = true;
};
