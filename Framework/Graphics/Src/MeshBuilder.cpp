#include "Precompiled.h"
#include "MeshBuilder.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using Math::Vector2;
using Math::Vector3;

namespace
{
	// ---------------------------------------------------------------- boxes

	struct BoxFace
	{
		Vector3 normal;	// direction the face points to
		Vector3 axisA;	// the two axes spanning the face; cross(A, B) == -normal,
		Vector3 axisB;	// which makes (-A-B, -A+B, A+B, A-B) clockwise seen from outside
		float shade;	// brightness used when the whole cube has a single color
	};

	const BoxFace kBoxFaces[6] =
	{
		{ { 0, 0, -1 }, { 1, 0, 0 }, { 0, 1, 0 }, 0.85f },	// front
		{ { 0, 0, 1 }, { 0, 1, 0 }, { 1, 0, 0 }, 0.55f },	// back
		{ { 1, 0, 0 }, { 0, 0, 1 }, { 0, 1, 0 }, 0.70f },	// right
		{ { -1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 }, 0.60f },	// left
		{ { 0, 1, 0 }, { 1, 0, 0 }, { 0, 0, 1 }, 1.00f },	// top
		{ { 0, -1, 0 }, { 0, 0, 1 }, { 1, 0, 0 }, 0.40f },	// bottom
	};

	Vector3 Scale(const Vector3& v, const Vector3& s)
	{
		return { v.x * s.x, v.y * s.y, v.z * s.z };
	}

	MeshPC BuildBox(const Vector3& halfSize, const Color (&faceColors)[6])
	{
		MeshPC mesh;
		for (int i = 0; i < 6; ++i)
		{
			const BoxFace& face = kBoxFaces[i];
			const Vector3 center = Scale(face.normal, halfSize);
			const Vector3 a = Scale(face.axisA, halfSize);
			const Vector3 b = Scale(face.axisB, halfSize);

			const uint32_t first = static_cast<uint32_t>(mesh.vertices.size());
			mesh.vertices.push_back({ center - a - b, faceColors[i] });
			mesh.vertices.push_back({ center - a + b, faceColors[i] });
			mesh.vertices.push_back({ center + a + b, faceColors[i] });
			mesh.vertices.push_back({ center + a - b, faceColors[i] });

			mesh.indices.insert(mesh.indices.end(), { first, first + 1, first + 2, first, first + 2, first + 3 });
		}
		return mesh;
	}

	// ---------------------------------------------------------------- spheres

	struct SphereData
	{
		std::vector<Vector3> positions;
		std::vector<Vector2> uvs;
		std::vector<uint32_t> indices;
	};

	SphereData BuildSphere(int slices, int rings, float radius, bool inward)
	{
		slices = std::max(slices, 3);
		rings = std::max(rings, 2);

		SphereData data;
		for (int ring = 0; ring <= rings; ++ring)
		{
			const float v = static_cast<float>(ring) / static_cast<float>(rings);
			const float phi = v * Math::Constants::Pi;	// 0 = north pole, pi = south pole
			for (int slice = 0; slice <= slices; ++slice)
			{
				const float u = static_cast<float>(slice) / static_cast<float>(slices);
				const float theta = u * Math::Constants::TwoPi;

				// u grows toward +X when looking at the sphere from the outside (camera on -Z)
				data.positions.push_back({
					radius * std::sin(phi) * std::sin(theta),
					radius * std::cos(phi),
					-radius * std::sin(phi) * std::cos(theta) });

				// seen from the inside the image would be mirrored, so flip u for the sky
				data.uvs.push_back({ inward ? 1.0f - u : u, v });
			}
		}

		const uint32_t stride = static_cast<uint32_t>(slices + 1);
		for (int ring = 0; ring < rings; ++ring)
		{
			for (int slice = 0; slice < slices; ++slice)
			{
				const uint32_t a = static_cast<uint32_t>(ring) * stride + static_cast<uint32_t>(slice);
				const uint32_t b = a + 1;
				const uint32_t c = a + stride;
				const uint32_t d = c + 1;
				if (inward)
				{
					data.indices.insert(data.indices.end(), { a, c, b, b, c, d });
				}
				else
				{
					data.indices.insert(data.indices.end(), { a, b, c, b, d, c });
				}
			}
		}
		return data;
	}

	MeshPX ToMeshPX(const SphereData& data)
	{
		MeshPX mesh;
		for (size_t i = 0; i < data.positions.size(); ++i)
		{
			mesh.vertices.push_back({ data.positions[i], data.uvs[i] });
		}
		mesh.indices = data.indices;
		return mesh;
	}

	// ---------------------------------------------------------------- planes

	struct PlaneVertex
	{
		Vector3 position;
		Vector2 uv;
		int row;
		int column;
	};

	std::vector<PlaneVertex> BuildPlaneVertices(int rows, int columns, float spacing, bool horizontal)
	{
		rows = std::max(rows, 1);
		columns = std::max(columns, 1);

		std::vector<PlaneVertex> vertices;
		for (int row = 0; row <= rows; ++row)
		{
			for (int column = 0; column <= columns; ++column)
			{
				const float x = (static_cast<float>(column) - columns * 0.5f) * spacing;
				const float other = (static_cast<float>(row) - rows * 0.5f) * spacing;
				const Vector3 position = horizontal ? Vector3(x, 0.0f, other) : Vector3(x, other, 0.0f);
				const Vector2 uv(static_cast<float>(column) / columns, 1.0f - static_cast<float>(row) / rows);
				vertices.push_back({ position, uv, row, column });
			}
		}
		return vertices;
	}

	std::vector<uint32_t> BuildPlaneIndices(int rows, int columns)
	{
		rows = std::max(rows, 1);
		columns = std::max(columns, 1);

		std::vector<uint32_t> indices;
		const uint32_t stride = static_cast<uint32_t>(columns + 1);
		for (int row = 0; row < rows; ++row)
		{
			for (int column = 0; column < columns; ++column)
			{
				const uint32_t a = static_cast<uint32_t>(row) * stride + static_cast<uint32_t>(column);	// this row, this column
				const uint32_t b = a + stride;															// next row
				indices.insert(indices.end(), { a, b, b + 1, a, b + 1, a + 1 });
			}
		}
		return indices;
	}
}

// -------------------------------------------------------------------- boxes

MeshPC MeshBuilder::CreateCubePC(float size)
{
	const Color faceColors[6] =
	{
		Colors::Tomato, Colors::Teal, Colors::Gold, Colors::Indigo, Colors::Lime, Colors::Pink
	};
	const float half = size * 0.5f;
	return BuildBox({ half, half, half }, faceColors);
}

MeshPC MeshBuilder::CreateCubePC(float size, const Color& color)
{
	Color faceColors[6];
	for (int i = 0; i < 6; ++i)
	{
		faceColors[i] = color * kBoxFaces[i].shade;
	}
	const float half = size * 0.5f;
	return BuildBox({ half, half, half }, faceColors);
}

MeshPX MeshBuilder::CreateCubePX(float size)
{
	const float half = size * 0.5f;
	const Vector3 halfSize(half, half, half);
	const Vector2 corners[4] = { { 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f } };

	MeshPX mesh;
	for (const BoxFace& face : kBoxFaces)
	{
		const Vector3 center = Scale(face.normal, halfSize);
		const Vector3 a = Scale(face.axisA, halfSize);
		const Vector3 b = Scale(face.axisB, halfSize);

		const uint32_t first = static_cast<uint32_t>(mesh.vertices.size());
		mesh.vertices.push_back({ center - a - b, corners[0] });
		mesh.vertices.push_back({ center - a + b, corners[1] });
		mesh.vertices.push_back({ center + a + b, corners[2] });
		mesh.vertices.push_back({ center + a - b, corners[3] });
		mesh.indices.insert(mesh.indices.end(), { first, first + 1, first + 2, first, first + 2, first + 3 });
	}
	return mesh;
}

MeshPC MeshBuilder::CreateRectanglePC(float width, float height, float depth)
{
	const Color faceColors[6] =
	{
		Colors::Orange, Colors::Crimson, Colors::Amber, Colors::Maroon, Colors::Gold, Colors::Sand
	};
	return BuildBox({ width * 0.5f, height * 0.5f, depth * 0.5f }, faceColors);
}

// -------------------------------------------------------------------- planes

MeshPC MeshBuilder::CreatePlanePC(int rows, int columns, float spacing, bool horizontal)
{
	MeshPC mesh;
	for (const PlaneVertex& v : BuildPlaneVertices(rows, columns, spacing, horizontal))
	{
		const Color color = ((v.row + v.column) % 2 == 0) ? Colors::Slate : Colors::Charcoal;
		mesh.vertices.push_back({ v.position, color });
	}
	mesh.indices = BuildPlaneIndices(rows, columns);
	return mesh;
}

MeshPX MeshBuilder::CreatePlanePX(int rows, int columns, float spacing, bool horizontal)
{
	MeshPX mesh;
	for (const PlaneVertex& v : BuildPlaneVertices(rows, columns, spacing, horizontal))
	{
		mesh.vertices.push_back({ v.position, v.uv });
	}
	mesh.indices = BuildPlaneIndices(rows, columns);
	return mesh;
}

// -------------------------------------------------------------------- cylinder

MeshPC MeshBuilder::CreateCylinderPC(int slices, int rings)
{
	slices = std::max(slices, 3);
	rings = std::max(rings, 1);

	constexpr float radius = 0.5f;
	constexpr float halfHeight = 0.5f;

	MeshPC mesh;

	// side
	for (int ring = 0; ring <= rings; ++ring)
	{
		const float v = static_cast<float>(ring) / static_cast<float>(rings);
		const float y = halfHeight - v * 2.0f * halfHeight;
		const Color color = Math::Lerp(Colors::Orange, Colors::Crimson, v);
		for (int slice = 0; slice <= slices; ++slice)
		{
			const float theta = static_cast<float>(slice) / static_cast<float>(slices) * Math::Constants::TwoPi;
			mesh.vertices.push_back({ { radius * std::sin(theta), y, -radius * std::cos(theta) }, color });
		}
	}

	const uint32_t stride = static_cast<uint32_t>(slices + 1);
	for (int ring = 0; ring < rings; ++ring)
	{
		for (int slice = 0; slice < slices; ++slice)
		{
			const uint32_t a = static_cast<uint32_t>(ring) * stride + static_cast<uint32_t>(slice);
			const uint32_t b = a + 1;
			const uint32_t c = a + stride;
			const uint32_t d = c + 1;
			mesh.indices.insert(mesh.indices.end(), { a, b, c, b, d, c });
		}
	}

	// caps: a center vertex and a separate rim so the cap colors do not bleed into the side
	for (int cap = 0; cap < 2; ++cap)
	{
		const bool top = (cap == 0);
		const float y = top ? halfHeight : -halfHeight;
		const Color color = top ? Colors::Gold : Colors::Maroon;

		const uint32_t center = static_cast<uint32_t>(mesh.vertices.size());
		mesh.vertices.push_back({ { 0.0f, y, 0.0f }, color });

		const uint32_t rim = center + 1;
		for (int slice = 0; slice <= slices; ++slice)
		{
			const float theta = static_cast<float>(slice) / static_cast<float>(slices) * Math::Constants::TwoPi;
			mesh.vertices.push_back({ { radius * std::sin(theta), y, -radius * std::cos(theta) }, color });
		}

		for (int slice = 0; slice < slices; ++slice)
		{
			const uint32_t p = rim + static_cast<uint32_t>(slice);
			if (top)
			{
				mesh.indices.insert(mesh.indices.end(), { center, p + 1, p });
			}
			else
			{
				mesh.indices.insert(mesh.indices.end(), { center, p, p + 1 });
			}
		}
	}
	return mesh;
}

// -------------------------------------------------------------------- pyramid

MeshPC MeshBuilder::CreatePyramidPC(int sides, float radius, float height)
{
	sides = std::max(sides, 3);

	const Color palette[] = { Colors::Coral, Colors::Gold, Colors::Teal, Colors::Purple, Colors::Lime, Colors::SkyBlue };
	const float baseY = -height * 0.5f;
	const Vector3 apex(0.0f, height * 0.5f, 0.0f);

	auto rim = [&](int i)
	{
		const float theta = static_cast<float>(i) / static_cast<float>(sides) * Math::Constants::TwoPi;
		return Vector3(radius * std::sin(theta), baseY, -radius * std::cos(theta));
	};

	MeshPC mesh;
	for (int i = 0; i < sides; ++i)
	{
		const Color color = palette[i % 6];
		const uint32_t first = static_cast<uint32_t>(mesh.vertices.size());
		mesh.vertices.push_back({ apex, color });
		mesh.vertices.push_back({ rim(i + 1), color });
		mesh.vertices.push_back({ rim(i), color });
		mesh.indices.insert(mesh.indices.end(), { first, first + 1, first + 2 });
	}

	// the base is a fan that looks down
	const uint32_t center = static_cast<uint32_t>(mesh.vertices.size());
	mesh.vertices.push_back({ { 0.0f, baseY, 0.0f }, Colors::Maroon });
	for (int i = 0; i < sides; ++i)
	{
		mesh.vertices.push_back({ rim(i), Colors::Maroon });
	}
	for (int i = 0; i < sides; ++i)
	{
		const uint32_t p = center + 1 + static_cast<uint32_t>(i);
		const uint32_t next = center + 1 + static_cast<uint32_t>((i + 1) % sides);
		mesh.indices.insert(mesh.indices.end(), { center, p, next });
	}
	return mesh;
}

// -------------------------------------------------------------------- spheres

MeshPC MeshBuilder::CreateSpherePC(int slices, int rings, float radius)
{
	const SphereData data = BuildSphere(slices, rings, radius, false);

	MeshPC mesh;
	for (size_t i = 0; i < data.positions.size(); ++i)
	{
		// latitude gradient with every other meridian slightly darker
		const Color base = Math::Lerp(Colors::Turquoise, Colors::Indigo, data.uvs[i].y);
		const int slice = static_cast<int>(i % static_cast<size_t>(std::max(slices, 3) + 1));
		mesh.vertices.push_back({ data.positions[i], (slice % 2 == 0) ? base : base * 0.85f });
	}
	mesh.indices = data.indices;
	return mesh;
}

MeshPX MeshBuilder::CreateSpherePX(int slices, int rings, float radius)
{
	return ToMeshPX(BuildSphere(slices, rings, radius, false));
}

MeshPX MeshBuilder::CreateSkySpherePX(int slices, int rings, float radius)
{
	return ToMeshPX(BuildSphere(slices, rings, radius, true));
}

// -------------------------------------------------------------------- obj files

namespace
{
	// "12", "12/5", "12//7" or "12/5/7" -> position and texture indices (0 when missing), 1-based like the file
	void ParseCorner(const char* text, int& position, int& uv)
	{
		char* end = nullptr;
		position = static_cast<int>(std::strtol(text, &end, 10));
		uv = 0;
		if (*end == '/' && *(end + 1) != '/')
		{
			uv = static_cast<int>(std::strtol(end + 1, nullptr, 10));
		}
	}
}

MeshPX MeshBuilder::CreateOBJPX(const std::filesystem::path& filePath, float scale)
{
	FILE* file = nullptr;
	fopen_s(&file, filePath.u8string().c_str(), "r");
	ASSERT(file != nullptr, "MeshBuilder: failed to open %s", filePath.u8string().c_str());

	std::vector<Vector3> positions;
	std::vector<Vector2> uvs;

	MeshPX mesh;
	std::map<uint64_t, uint32_t> lookup;	// (position, uv) pair -> index of the vertex made for it

	auto vertexFor = [&](int position, int uv)
	{
		// negative indices count back from the end of what has been read so far
		const int p = (position < 0) ? static_cast<int>(positions.size()) + position : position - 1;
		const int t = (uv < 0) ? static_cast<int>(uvs.size()) + uv : uv - 1;
		const uint64_t key = (static_cast<uint64_t>(p) << 32) | static_cast<uint32_t>(t + 1);

		auto found = lookup.find(key);
		if (found != lookup.end())
		{
			return found->second;
		}

		VertexPX vertex;
		vertex.position = positions[p];
		vertex.uvCoord = (t >= 0 && t < static_cast<int>(uvs.size())) ? uvs[t] : Vector2::Zero;
		mesh.vertices.push_back(vertex);

		const uint32_t index = static_cast<uint32_t>(mesh.vertices.size() - 1);
		lookup[key] = index;
		return index;
	};

	char line[512];
	while (fgets(line, static_cast<int>(sizeof(line)), file) != nullptr)
	{
		if (line[0] == 'v' && line[1] == ' ')
		{
			float x = 0.0f, y = 0.0f, z = 0.0f;
			sscanf_s(line + 2, "%f %f %f", &x, &y, &z);
			positions.push_back(Vector3(x, y, -z) * scale);
		}
		else if (line[0] == 'v' && line[1] == 't')
		{
			float u = 0.0f, v = 0.0f;
			sscanf_s(line + 2, "%f %f", &u, &v);
			uvs.push_back(Vector2(u, 1.0f - v));
		}
		else if (line[0] == 'f' && line[1] == ' ')
		{
			uint32_t corners[32];
			int count = 0;

			char* context = nullptr;
			for (char* token = strtok_s(line + 2, " \t\r\n", &context); token != nullptr && count < 32; token = strtok_s(nullptr, " \t\r\n", &context))
			{
				int position = 0, uv = 0;
				ParseCorner(token, position, uv);
				corners[count++] = vertexFor(position, uv);
			}

			// fan around the first corner, reversed so the triangles come out clockwise
			for (int i = 1; i + 1 < count; ++i)
			{
				mesh.indices.push_back(corners[0]);
				mesh.indices.push_back(corners[i + 1]);
				mesh.indices.push_back(corners[i]);
			}
		}
	}
	fclose(file);

	return mesh;
}
