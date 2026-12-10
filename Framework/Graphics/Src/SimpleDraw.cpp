#include "Precompiled.h"
#include "SimpleDraw.h"

#include "Camera.h"
#include "ConstantBuffer.h"
#include "MeshBuffer.h"
#include "PixelShader.h"
#include "VertexShader.h"
#include "VertexTypes.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using Math::Matrix4;
using Math::Vector3;

namespace
{
	struct DebugDrawData
	{
		VertexShader vertexShader;
		PixelShader pixelShader;
		ConstantBuffer transformBuffer;
		MeshBuffer lineBuffer;
		MeshBuffer faceBuffer;

		std::vector<VertexPC> lines;
		std::vector<VertexPC> faces;
		uint32_t maxVertexCount = 0;
	};

	std::unique_ptr<DebugDrawData> sState;

	// the eight corners of a box: bit 0 = x (min/max), bit 1 = y, bit 2 = z
	Vector3 Corner(const Vector3& lo, const Vector3& hi, int index)
	{
		return { (index & 1) ? hi.x : lo.x, (index & 2) ? hi.y : lo.y, (index & 4) ? hi.z : lo.z };
	}
}

void SimpleDraw::StaticInitialize(uint32_t maxVertexCount)
{
	ASSERT(sState == nullptr, "SimpleDraw: already initialized");
	sState = std::make_unique<DebugDrawData>();
	sState->maxVertexCount = maxVertexCount;
	sState->lines.reserve(maxVertexCount);
	sState->faces.reserve(maxVertexCount);

	const std::filesystem::path shaderPath = L"../../Assets/Shaders/DoTransform.fx";
	sState->vertexShader.Initialize<VertexPC>(shaderPath);
	sState->pixelShader.Initialize(shaderPath);
	sState->transformBuffer.Initialize(sizeof(Matrix4));

	sState->lineBuffer.Initialize(nullptr, sizeof(VertexPC), maxVertexCount, true);
	sState->lineBuffer.SetTopology(MeshBuffer::Topology::Lines);
	sState->faceBuffer.Initialize(nullptr, sizeof(VertexPC), maxVertexCount, true);
	sState->faceBuffer.SetTopology(MeshBuffer::Topology::Triangles);
}

void SimpleDraw::StaticTerminate()
{
	if (sState == nullptr)
	{
		return;
	}
	sState->faceBuffer.Terminate();
	sState->lineBuffer.Terminate();
	sState->transformBuffer.Terminate();
	sState->pixelShader.Terminate();
	sState->vertexShader.Terminate();
	sState.reset();
}

void SimpleDraw::AddLine(const Vector3& v0, const Vector3& v1, const Color& color)
{
	if (sState->lines.size() + 2 > sState->maxVertexCount)
	{
		return;	// the buffer is full, extra shapes are dropped for this frame
	}
	sState->lines.push_back({ v0, color });
	sState->lines.push_back({ v1, color });
}

void SimpleDraw::AddFace(const Vector3& v0, const Vector3& v1, const Vector3& v2, const Color& color)
{
	if (sState->faces.size() + 3 > sState->maxVertexCount)
	{
		return;
	}
	sState->faces.push_back({ v0, color });
	sState->faces.push_back({ v1, color });
	sState->faces.push_back({ v2, color });
}

void SimpleDraw::AddAABB(const Vector3& min, const Vector3& max, const Color& color)
{
	// every pair of corners that differ in exactly one bit is an edge
	for (int a = 0; a < 8; ++a)
	{
		for (int bit = 1; bit <= 4; bit <<= 1)
		{
			if ((a & bit) == 0)
			{
				AddLine(Corner(min, max, a), Corner(min, max, a | bit), color);
			}
		}
	}
}

void SimpleDraw::AddAABB(float minX, float minY, float minZ, float maxX, float maxY, float maxZ, const Color& color)
{
	AddAABB({ minX, minY, minZ }, { maxX, maxY, maxZ }, color);
}

void SimpleDraw::AddFilledAABB(const Vector3& min, const Vector3& max, const Color& color)
{
	// each face lists its four corners clockwise as seen from outside
	static const int kFaces[6][4] =
	{
		{ 0, 2, 3, 1 },	// -Z
		{ 4, 5, 7, 6 },	// +Z
		{ 1, 3, 7, 5 },	// +X
		{ 0, 4, 6, 2 },	// -X
		{ 2, 6, 7, 3 },	// +Y
		{ 0, 1, 5, 4 }	// -Y
	};
	for (const auto& face : kFaces)
	{
		const Vector3 p0 = Corner(min, max, face[0]);
		const Vector3 p1 = Corner(min, max, face[1]);
		const Vector3 p2 = Corner(min, max, face[2]);
		const Vector3 p3 = Corner(min, max, face[3]);
		AddFace(p0, p1, p2, color);
		AddFace(p0, p2, p3, color);
	}
}

void SimpleDraw::AddFilledAABB(float minX, float minY, float minZ, float maxX, float maxY, float maxZ, const Color& color)
{
	AddFilledAABB({ minX, minY, minZ }, { maxX, maxY, maxZ }, color);
}

void SimpleDraw::AddSphere(uint32_t slices, uint32_t rings, float radius, const Color& color, const Vector3& origin)
{
	slices = std::max<uint32_t>(slices, 3);
	rings = std::max<uint32_t>(rings, 2);
	const float sliceStep = Math::Constants::TwoPi / static_cast<float>(slices);
	const float ringStep = Math::Constants::Pi / static_cast<float>(rings);

	auto point = [&](float phi, float theta)
	{
		return origin + Vector3(radius * std::sin(phi) * std::cos(theta), radius * std::cos(phi), radius * std::sin(phi) * std::sin(theta));
	};

	// latitude circles
	for (uint32_t r = 1; r < rings; ++r)
	{
		const float phi = static_cast<float>(r) * ringStep;
		for (uint32_t s = 0; s < slices; ++s)
		{
			AddLine(point(phi, static_cast<float>(s) * sliceStep), point(phi, static_cast<float>(s + 1) * sliceStep), color);
		}
	}
	// longitude lines from pole to pole
	for (uint32_t s = 0; s < slices; ++s)
	{
		const float theta = static_cast<float>(s) * sliceStep;
		for (uint32_t r = 0; r < rings; ++r)
		{
			AddLine(point(static_cast<float>(r) * ringStep, theta), point(static_cast<float>(r + 1) * ringStep, theta), color);
		}
	}
}

void SimpleDraw::AddGroundPlane(float size, const Color& color)
{
	const float half = size * 0.5f;
	const int cells = static_cast<int>(size);
	for (int i = 0; i <= cells; ++i)
	{
		const float offset = -half + static_cast<float>(i);
		AddLine({ offset, 0.0f, -half }, { offset, 0.0f, half }, color);
		AddLine({ -half, 0.0f, offset }, { half, 0.0f, offset }, color);
	}
}

void SimpleDraw::AddGroundCircle(uint32_t slices, float radius, const Color& color, const Vector3& origin)
{
	slices = std::max<uint32_t>(slices, 3);
	const float step = Math::Constants::TwoPi / static_cast<float>(slices);
	for (uint32_t s = 0; s < slices; ++s)
	{
		const float a0 = static_cast<float>(s) * step;
		const float a1 = static_cast<float>(s + 1) * step;
		AddLine(origin + Vector3(radius * std::cos(a0), 0.0f, radius * std::sin(a0)), origin + Vector3(radius * std::cos(a1), 0.0f, radius * std::sin(a1)), color);
	}
}

void SimpleDraw::AddTransform(const Matrix4& matrix)
{
	// the rows of the matrix are the object's axes; the last row is where it sits
	const Vector3 origin(matrix._41, matrix._42, matrix._43);
	const Vector3 right(matrix._11, matrix._12, matrix._13);
	const Vector3 up(matrix._21, matrix._22, matrix._23);
	const Vector3 forward(matrix._31, matrix._32, matrix._33);
	AddLine(origin, origin + right, Colors::Red);
	AddLine(origin, origin + up, Colors::Green);
	AddLine(origin, origin + forward, Colors::Blue);
}

void SimpleDraw::Render(const Camera& camera)
{
	const Matrix4 viewProjection = camera.GetViewMatrix() * camera.GetProjectionMatrix();
	sState->transformBuffer.Update(&viewProjection);

	sState->vertexShader.Bind();
	sState->pixelShader.Bind();
	sState->transformBuffer.BindVS(0);

	if (!sState->lines.empty())
	{
		sState->lineBuffer.Update(sState->lines.data(), static_cast<uint32_t>(sState->lines.size()));
		sState->lineBuffer.Render();
	}
	if (!sState->faces.empty())
	{
		sState->faceBuffer.Update(sState->faces.data(), static_cast<uint32_t>(sState->faces.size()));
		sState->faceBuffer.Render();
	}
	sState->lines.clear();
	sState->faces.clear();
}
