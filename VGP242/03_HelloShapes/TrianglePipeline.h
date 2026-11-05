#pragma once
#include <BlitzEngine/Inc/BlitzEngine.h>
#include <wrl/client.h>

class TrianglePipeline
{
public:
    void Initialize(const wchar_t* shaderName, const void* vertices, UINT stride, UINT count,
        const D3D11_INPUT_ELEMENT_DESC* elements, UINT elementCount);
    void Render() const;
    void Terminate();

private:
    Microsoft::WRL::ComPtr<ID3D11Buffer> mVertexBuffer;
    Microsoft::WRL::ComPtr<ID3D11VertexShader> mVertexShader;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> mPixelShader;
    Microsoft::WRL::ComPtr<ID3D11InputLayout> mInputLayout;
    UINT mStride = 0;
    UINT mVertexCount = 0;
};
