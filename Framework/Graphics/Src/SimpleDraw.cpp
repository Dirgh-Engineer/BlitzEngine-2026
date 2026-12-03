#include "Precompiled.h"
#include "../Inc/SimpleDraw.h"
#include "../Inc/GraphicsSystem.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <stdexcept>

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace DirectX;

namespace
{
    using Math::Vector3;

    std::array<Vector3, 8> Corners(Vector3 a, Vector3 b)
    {
        const Vector3 lo{std::min(a.x,b.x), std::min(a.y,b.y), std::min(a.z,b.z)};
        const Vector3 hi{std::max(a.x,b.x), std::max(a.y,b.y), std::max(a.z,b.z)};
        return {{{lo.x,lo.y,lo.z}, {lo.x,hi.y,lo.z}, {hi.x,hi.y,lo.z}, {hi.x,lo.y,lo.z},
                 {lo.x,lo.y,hi.z}, {lo.x,hi.y,hi.z}, {hi.x,hi.y,hi.z}, {hi.x,lo.y,hi.z}}};
    }

    Color Shade(Color color, float scale)
    {
        return {color.x * scale, color.y * scale, color.z * scale, color.w};
    }

    Vector3 CirclePoint(int slice, int slices, float radius)
    {
        const float angle = XM_2PI * (slice % slices) / slices;
        return {radius * std::cos(angle), 0, radius * std::sin(angle)};
    }
}

void SimpleDraw::Initialize(const std::filesystem::path& shaderPath)
{
    mVertexShader.Initialize(shaderPath, VertexPC::Format);
    mPixelShader.Initialize(shaderPath);
    mTransform.Initialize();
    mLines.reserve(MaxVertices);
    mFaces.reserve(MaxVertices);

    auto* device = GraphicsSystem::Get()->GetDevice();
    D3D11_BUFFER_DESC buffer{};
    buffer.ByteWidth = MaxVertices * sizeof(VertexPC);
    buffer.Usage = D3D11_USAGE_DYNAMIC;
    buffer.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    buffer.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    if (FAILED(device->CreateBuffer(&buffer, nullptr, mVertexBuffer.ReleaseAndGetAddressOf())))
        throw std::runtime_error("Could not create the SimpleDraw vertex buffer.");

    D3D11_BLEND_DESC blend{};
    auto& target = blend.RenderTarget[0];
    target.BlendEnable = TRUE;
    target.SrcBlend = D3D11_BLEND_SRC_ALPHA;
    target.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    target.BlendOp = D3D11_BLEND_OP_ADD;
    target.SrcBlendAlpha = D3D11_BLEND_ONE;
    target.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
    target.BlendOpAlpha = D3D11_BLEND_OP_ADD;
    target.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    if (FAILED(device->CreateBlendState(&blend, mBlendState.ReleaseAndGetAddressOf())))
        throw std::runtime_error("Could not create the SimpleDraw blend state.");
}

void SimpleDraw::Terminate()
{
    mFaces.clear();
    mLines.clear();
    mBlendState.Reset();
    mVertexBuffer.Reset();
    mTransform.Terminate();
    mPixelShader.Terminate();
    mVertexShader.Terminate();
}

void SimpleDraw::AddLine(Vector3 a, Vector3 b, Color color)
{
    if (mLines.size() + 2 <= MaxVertices)
        mLines.insert(mLines.end(), {{a,color}, {b,color}});
}

void SimpleDraw::AddFace(Vector3 a, Vector3 b, Vector3 c, Color color)
{
    if (mFaces.size() + 3 <= MaxVertices)
        mFaces.insert(mFaces.end(), {{a,color}, {b,color}, {c,color}});
}

void SimpleDraw::AddAABB(Vector3 min, Vector3 max, Color color)
{
    const auto c = Corners(min, max);
    constexpr int edges[][2] = {{0,1},{1,2},{2,3},{3,0},{4,5},{5,6},
        {6,7},{7,4},{0,4},{1,5},{2,6},{3,7}};
    for (const auto& edge : edges)
        AddLine(c[edge[0]], c[edge[1]], color);
}

void SimpleDraw::AddFilledAABB(Vector3 min, Vector3 max, Color color)
{
    const auto c = Corners(min, max);
    constexpr int quads[][4] = {{0,1,2,3},{7,6,5,4},{4,5,1,0},
        {3,2,6,7},{1,5,6,2},{4,0,3,7}};
    constexpr float shades[] = {0.91f,0.75f,0.69f,0.80f,1.0f,0.54f};
    for (size_t i = 0; i < std::size(quads); ++i)
    {
        const auto& q = quads[i];
        const auto face = Shade(color, shades[i]);
        AddFace(c[q[0]], c[q[1]], c[q[2]], face);
        AddFace(c[q[0]], c[q[2]], c[q[3]], face);
    }
}

void SimpleDraw::AddSphere(int slices, int rings, float radius, Color color, Vector3 origin)
{
    if (slices < 3 || rings < 2 || radius <= 0)
        return;
    const auto point = [&](int ring, int slice)
    {
        if (ring == 0 || ring == rings)
            return origin + Vector3{0, ring == 0 ? radius : -radius, 0};
        const float latitude = XM_PI * ring / rings;
        auto position = CirclePoint(slice, slices, radius * std::sin(latitude));
        position.y = radius * std::cos(latitude);
        return origin + position;
    };
    for (int ring = 0; ring < rings; ++ring)
    {
        for (int slice = 0; slice < slices; ++slice)
        {
            const auto a = point(ring, slice);
            if (ring > 0)
                AddLine(a, point(ring, slice + 1), color);
            AddLine(a, point(ring + 1, slice), color);
        }
    }
}

void SimpleDraw::AddGroundPlane(float size, Color color)
{
    if (size <= 0)
        return;
    const float half = size * 0.5f;
    const int cells = std::clamp(static_cast<int>(std::ceil(size)), 1, 100);
    for (int i = 0; i <= cells; ++i)
    {
        const float p = -half + size * i / cells;
        AddLine({p,0,-half}, {p,0,half}, color);
        AddLine({-half,0,p}, {half,0,p}, color);
    }
}

void SimpleDraw::AddGroundCircle(int slices, float radius, Color color, Vector3 origin)
{
    if (slices < 3 || radius <= 0)
        return;
    for (int slice = 0; slice < slices; ++slice)
        AddLine(origin + CirclePoint(slice, slices, radius),
            origin + CirclePoint(slice + 1, slices, radius), color);
}

void SimpleDraw::AddTransform(const XMMATRIX& transform, float axisLength, Color color)
{
    const auto point = [&](float x, float y, float z)
    {
        XMFLOAT3 result;
        XMStoreFloat3(&result, XMVector3TransformCoord(XMVectorSet(x,y,z,1), transform));
        return Vector3{result.x,result.y,result.z};
    };
    const auto origin = point(0,0,0);
    AddLine(origin, point(axisLength,0,0), color);
    AddLine(origin, point(0,axisLength,0), Shade(color, 0.78f));
    AddLine(origin, point(0,0,axisLength), Shade(color, 0.56f));
}

void SimpleDraw::DrawBatch(const std::vector<VertexPC>& vertices, D3D11_PRIMITIVE_TOPOLOGY topology)
{
    if (vertices.empty())
        return;

    auto* context = GraphicsSystem::Get()->GetContext();
    D3D11_MAPPED_SUBRESOURCE destination{};
    if (FAILED(context->Map(mVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &destination)))
        throw std::runtime_error("Could not update the SimpleDraw vertex buffer.");
    std::memcpy(destination.pData, vertices.data(), vertices.size() * sizeof(VertexPC));
    context->Unmap(mVertexBuffer.Get(), 0);

    const UINT stride = sizeof(VertexPC);
    const UINT offset = 0;
    context->IASetVertexBuffers(0, 1, mVertexBuffer.GetAddressOf(), &stride, &offset);
    context->IASetPrimitiveTopology(topology);
    context->Draw(static_cast<UINT>(vertices.size()), 0);
}

void SimpleDraw::Render(const Camera& camera, float horizontalOffset)
{
    auto* graphics = GraphicsSystem::Get();
    XMFLOAT4X4 transform;
    XMStoreFloat4x4(&transform, XMMatrixTranspose(camera.GetViewMatrix()
        * camera.GetProjectionMatrix(graphics->GetBackBufferAspectRatio())
        * XMMatrixTranslation(horizontalOffset, 0.0f, 0.0f)));
    mTransform.Update(transform);
    mTransform.BindVS(0);
    mVertexShader.Bind();
    mPixelShader.Bind();

    auto* context = graphics->GetContext();
    Microsoft::WRL::ComPtr<ID3D11BlendState> previous;
    float factor[4]{};
    UINT mask = 0;
    context->OMGetBlendState(previous.GetAddressOf(), factor, &mask);
    context->OMSetBlendState(mBlendState.Get(), nullptr, 0xffffffffu);
    try
    {
        DrawBatch(mFaces, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        DrawBatch(mLines, D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
    }
    catch (...)
    {
        context->OMSetBlendState(previous.Get(), factor, mask);
        throw;
    }
    context->OMSetBlendState(previous.Get(), factor, mask);
    mFaces.clear();
    mLines.clear();
}
