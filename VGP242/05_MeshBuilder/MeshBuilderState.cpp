#include "MeshBuilderState.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;
using namespace DirectX;

namespace
{
    std::filesystem::path GetShaderPath(const wchar_t* filename)
    {
        std::wstring executable(32768, L'\0');
        const DWORD length = GetModuleFileNameW(nullptr, executable.data(),
            static_cast<DWORD>(executable.size()));
        if (length == 0 || length >= executable.size())
            throw std::runtime_error("Cannot locate MeshBuilder executable");
        executable.resize(length);
        const auto path = std::filesystem::path(executable).parent_path()
            / L"Assets" / L"Shaders" / filename;
        if (!std::filesystem::exists(path))
            throw std::runtime_error("MeshBuilder shader is missing: " + path.string());
        return path;
    }

    // Position/color vertices and the indices of each triangle.
    struct MeshPC
    {
        std::vector<VertexPC> vertices;
        std::vector<uint32_t> indices;

        uint32_t AddVertex(Math::Vector3 position, Color color)
        {
            // Share corners where the full vertex matches. Faces with different
            // colors keep separate vertices so the shader preserves each color.
            const auto found = std::find_if(vertices.begin(), vertices.end(),
                [&](const VertexPC& v)
                {
                    return v.position.x == position.x && v.position.y == position.y
                        && v.position.z == position.z && v.color.x == color.x
                        && v.color.y == color.y && v.color.z == color.z && v.color.w == color.w;
                });
            if (found != vertices.end())
                return static_cast<uint32_t>(found - vertices.begin());

            vertices.push_back({position, color});
            return static_cast<uint32_t>(vertices.size() - 1);
        }

        void Triangle(Math::Vector3 a, Math::Vector3 b, Math::Vector3 c, Color color)
        {
            indices.push_back(AddVertex(a, color));
            indices.push_back(AddVertex(b, color));
            indices.push_back(AddVertex(c, color));
        }

        void Quad(Math::Vector3 a, Math::Vector3 b, Math::Vector3 c,
            Math::Vector3 d, Color color)
        {
            Triangle(a, b, c, color);
            Triangle(a, c, d, color);
        }
    };

    constexpr size_t HorizontalPlane = 3;
    constexpr size_t VerticalPlane = 4;

    const Color cyan    { 0.00f, 0.93f, 1.00f, 1.00f };
    const Color purple  { 0.55f, 0.17f, 1.00f, 1.00f };
    const Color magenta { 1.00f, 0.08f, 0.70f, 1.00f };
    const Color blue    { 0.10f, 0.35f, 1.00f, 1.00f };
    const Color violet  { 0.75f, 0.19f, 1.00f, 1.00f };
    const Color teal    { 0.00f, 0.67f, 0.82f, 1.00f };

    MeshPC CreateBox(float x, float y, float z)
    {
        MeshPC mesh;
        mesh.Quad({-x, -y, -z}, {-x, y, -z}, {x, y, -z}, {x, -y, -z}, cyan);    // front
        mesh.Quad({x, -y, z}, {x, y, z}, {-x, y, z}, {-x, -y, z}, purple);  // back
        mesh.Quad({-x, -y, z}, {-x, y, z}, {-x, y, -z}, {-x, -y, -z}, magenta); // left
        mesh.Quad({x, -y, -z}, {x, y, -z}, {x, y, z}, {x, -y, z}, blue);    // right
        mesh.Quad({-x, y, -z}, {-x, y, z}, {x, y, z}, {x, y, -z}, violet);  // top
        mesh.Quad({-x, -y, z}, {-x, -y, -z}, {x, -y, -z}, {x, -y, z}, teal);    // bottom
        return mesh;
    }

    MeshPC CreatePyramid()
    {
        MeshPC mesh;
        const Math::Vector3 a{-1.25f, -0.8f, -1.25f};
        const Math::Vector3 b{ 1.25f, -0.8f, -1.25f};
        const Math::Vector3 c{ 1.25f, -0.8f,  1.25f};
        const Math::Vector3 d{-1.25f, -0.8f,  1.25f};
        const Math::Vector3 apex{0.0f, 1.35f, 0.0f};
        mesh.Triangle(a, apex, b, cyan);
        mesh.Triangle(b, apex, c, blue);
        mesh.Triangle(c, apex, d, purple);
        mesh.Triangle(d, apex, a, magenta);
        mesh.Quad(a, b, c, d, teal);
        return mesh;
    }

    MeshPC CreatePlane(Math::Vector3 a, Math::Vector3 b, Math::Vector3 c,
        Math::Vector3 d, Color color)
    {
        MeshPC mesh;
        mesh.Quad(a, b, c, d, color);
        mesh.Quad(a, d, c, b, color); // Visible from either side during orbit.
        return mesh;
    }

    constexpr int Slices = 24;

    Math::Vector3 RingPoint(int slice, float radius, float height)
    {
        const float angle = XM_2PI * (slice % Slices) / Slices;
        return {radius * std::cos(angle), height, radius * std::sin(angle)};
    }

    MeshPC CreateCylinder()
    {
        MeshPC mesh;
        constexpr float halfHeight = 1.25f;
        for (int slice = 0; slice < Slices; ++slice)
        {
            const auto a = RingPoint(slice, 1.0f, -halfHeight);
            const auto b = RingPoint(slice, 1.0f, halfHeight);
            const auto c = RingPoint(slice + 1, 1.0f, halfHeight);
            const auto d = RingPoint(slice + 1, 1.0f, -halfHeight);
            mesh.Quad(a, b, c, d, slice % 2 == 0 ? blue : purple);
            mesh.Triangle({0.0f, halfHeight, 0.0f}, c, b, cyan);
            mesh.Triangle({0.0f, -halfHeight, 0.0f}, a, d, teal);
        }
        return mesh;
    }

    constexpr int Stacks = 12;
    constexpr float SphereRadius = 1.25f;

    Math::Vector3 SpherePoint(int stack, int slice)
    {
        const float latitude = XM_PI * stack / Stacks;
        return RingPoint(slice, SphereRadius * std::sin(latitude),
            SphereRadius * std::cos(latitude));
    }

    MeshPC CreateSphere()
    {
        MeshPC mesh;
        for (int slice = 0; slice < Slices; ++slice)
        {
            const int next = slice + 1;
            mesh.Triangle({0.0f, SphereRadius, 0.0f},
                SpherePoint(1, next), SpherePoint(1, slice), cyan);
            for (int stack = 1; stack < Stacks - 1; ++stack)
            {
                mesh.Quad(SpherePoint(stack, slice), SpherePoint(stack, next),
                    SpherePoint(stack + 1, next), SpherePoint(stack + 1, slice),
                    stack % 2 == 0 ? violet : blue);
            }
            mesh.Triangle(SpherePoint(Stacks - 1, slice), SpherePoint(Stacks - 1, next),
                {0.0f, -SphereRadius, 0.0f}, purple);
        }
        return mesh;
    }
    // Keep these values in step with the material IDs in MeshPX.fx.
    enum TextureShape
    {
        CubePX, PlanePX, SpherePX, SkySpherePX,
        PyramidPX, BarrelPX, CratePX, DonutPX, CrystalPX
    };

    struct MeshPX
    {
        std::vector<VertexPX> vertices;
        std::vector<uint32_t> indices;
    };

    MeshPX CreateBoxPX(float x, float y, float z)
    {
        const auto box = CreateBox(x, y, z);
        MeshPX mesh;
        constexpr float uv[][2] = {{0, 1}, {0, 0}, {1, 0}, {1, 1}};
        for (size_t i = 0; i < box.vertices.size(); ++i)
            mesh.vertices.push_back({box.vertices[i].position, uv[i % 4][0], uv[i % 4][1]});
        mesh.indices = box.indices;
        return mesh;
    }

    MeshPX CreatePlanePX()
    {
        return {{
            {{-1.5f, 0, -1.5f}, 0, 1}, {{-1.5f, 0, 1.5f}, 0, 0},
            {{1.5f, 0, 1.5f}, 1, 0}, {{1.5f, 0, -1.5f}, 1, 1}
        }, {0, 1, 2, 0, 2, 3, 0, 2, 1, 0, 3, 2}};
    }

    MeshPX CreateSpherePX(float radius, bool inward)
    {
        constexpr int slices = 64;
        constexpr int stacks = 32;
        constexpr int stride = slices + 1;
        MeshPX mesh;
        for (int row = 0; row <= stacks; ++row)
        {
            const float v = static_cast<float>(row) / stacks;
            const float latitude = XM_PI * v;
            const float ring = row == 0 || row == stacks ? 0.0f : radius * std::sin(latitude);
            for (int column = 0; column <= slices; ++column)
            {
                const float u = static_cast<float>(column) / slices;
                // Duplicate the seam position with U=0 and U=1.
                const float longitude = column == slices ? 0.0f : XM_2PI * u;
                mesh.vertices.push_back({{ring * std::cos(longitude), radius * std::cos(latitude),
                    ring * std::sin(longitude)}, u, v});
            }
        }
        const auto triangle = [&](uint32_t a, uint32_t b, uint32_t c)
        {
            if (inward)
                std::swap(b, c);
            mesh.indices.insert(mesh.indices.end(), {a, b, c});
        };
        for (uint32_t row = 0; row < stacks; ++row)
        {
            for (uint32_t col = 0; col < slices; ++col)
            {
                const uint32_t a = row * stride + col;
                if (row != 0)
                    triangle(a, a + 1, a + stride + 1);
                if (row != stacks - 1)
                    triangle(a, a + stride + 1, a + stride);
            }
        }
        return mesh;
    }

    MeshPX CreatePyramidPX()
    {
        const auto pyramid = CreatePyramid();
        MeshPX mesh;
        constexpr float sideUV[][2] = {{0, 1}, {0.5f, 0}, {1, 1}};
        for (size_t i = 0; i < pyramid.indices.size(); ++i)
        {
            const auto position = pyramid.vertices[pyramid.indices[i]].position;
            const float u = i < 12 ? sideUV[i % 3][0] : (position.x + 1.25f) / 2.5f;
            const float v = i < 12 ? sideUV[i % 3][1] : 0.70f + 0.11f * position.z;
            mesh.indices.push_back(static_cast<uint32_t>(mesh.vertices.size()));
            mesh.vertices.push_back({position, u, v});
        }
        return mesh;
    }

    constexpr int CurvedSegments = 64;

    Math::Vector3 CircularPoint(int column, float radius, float height)
    {
        const float angle = XM_2PI * (column % CurvedSegments) / CurvedSegments;
        return {radius * std::cos(angle), height, radius * std::sin(angle)};
    }

    MeshPX CreateBarrelPX()
    {
        // Raised rolled rims and three steel ribs follow the barrel's vertical profile.
        constexpr float heights[] = {-1.26f, -1.22f, -1.17f, -1.12f, -0.68f, -0.63f,
            -0.55f, -0.50f, -0.09f, -0.04f, 0.04f, 0.09f, 0.50f, 0.55f, 0.63f, 0.68f,
            1.12f, 1.17f, 1.22f, 1.26f};
        constexpr float radii[] = {0.94f, 1.02f, 1.02f, 0.95f, 0.96f, 1.015f,
            1.015f, 0.97f, 0.98f, 1.035f, 1.035f, 0.98f, 0.97f, 1.015f, 1.015f, 0.96f,
            0.95f, 1.02f, 1.02f, 0.94f};
        static_assert(std::size(heights) == std::size(radii));
        constexpr uint32_t stride = CurvedSegments + 1;
        MeshPX mesh;
        for (size_t row = 0; row < std::size(heights); ++row)
        {
            const float v = (heights[row] + 1.26f) / 2.52f;
            for (int column = 0; column <= CurvedSegments; ++column)
                mesh.vertices.push_back({CircularPoint(column, radii[row], heights[row]),
                    static_cast<float>(column) / CurvedSegments, v});
        }
        for (uint32_t row = 0; row < std::size(heights) - 1; ++row)
        {
            for (uint32_t column = 0; column < CurvedSegments; ++column)
            {
                const uint32_t a = row * stride + column;
                mesh.indices.insert(mesh.indices.end(),
                    {a, a + stride, a + stride + 1, a, a + stride + 1, a + 1});
            }
        }
        for (const float height : {-1.26f, 1.26f})
        {
            const auto center = static_cast<uint32_t>(mesh.vertices.size());
            mesh.vertices.push_back({{0, height, 0}, 0.5f, 0.5f});
            for (int column = 0; column < CurvedSegments; ++column)
            {
                const auto point = CircularPoint(column, 0.94f, height);
                mesh.vertices.push_back({point, 0.5f + point.x * 0.47f, 0.34f + point.z * 0.32f});
            }
            for (uint32_t column = 0; column < CurvedSegments; ++column)
            {
                const uint32_t a = center + 1 + column;
                const uint32_t b = center + 1 + (column + 1) % CurvedSegments;
                if (height > 0)
                    mesh.indices.insert(mesh.indices.end(), {center, b, a});
                else
                    mesh.indices.insert(mesh.indices.end(), {center, a, b});
            }
        }
        return mesh;
    }

    MeshPX CreateDonutPX()
    {
        constexpr int tubeSegments = 32;
        constexpr uint32_t stride = tubeSegments + 1;
        MeshPX mesh;
        for (int slice = 0; slice <= CurvedSegments; ++slice)
        {
            for (int ring = 0; ring <= tubeSegments; ++ring)
            {
                const float u = static_cast<float>(slice) / CurvedSegments;
                const float v = static_cast<float>(ring) / tubeSegments;
                const float angle = XM_2PI * (ring % tubeSegments) / tubeSegments;
                mesh.vertices.push_back({
                    CircularPoint(slice, 0.93f + 0.42f * std::cos(angle), 0.42f * std::sin(angle)),
                    u, v});
            }
        }
        for (uint32_t slice = 0; slice < CurvedSegments; ++slice)
        {
            for (uint32_t ring = 0; ring < tubeSegments; ++ring)
            {
                const uint32_t a = slice * stride + ring;
                mesh.indices.insert(mesh.indices.end(),
                    {a, a + 1, a + stride + 1, a, a + stride + 1, a + stride});
            }
        }
        return mesh;
    }

    MeshPX CreateCrystalPX()
    {
        static constexpr int facets = 6;
        MeshPX mesh;
        const auto point = [](int side, float radius, float height, float turn)
        {
            const float angle = XM_2PI * (side % facets) / facets + turn;
            return Math::Vector3{radius * std::cos(angle), height, radius * std::sin(angle)};
        };
        const auto triangle = [&](VertexPX a, VertexPX b, VertexPX c)
        {
            const auto start = static_cast<uint32_t>(mesh.vertices.size());
            mesh.vertices.insert(mesh.vertices.end(), {a, b, c});
            mesh.indices.insert(mesh.indices.end(), {start, start + 1, start + 2});
        };
        for (int side = 0; side < facets; ++side)
        {
            const float u = static_cast<float>(side) / facets;
            const float next = static_cast<float>(side + 1) / facets;
            const VertexPX bottomA{point(side, 0.66f, -0.72f, 0.0f), u, 0.71f};
            const VertexPX bottomB{point(side + 1, 0.66f, -0.72f, 0.0f), next, 0.71f};
            const VertexPX topA{point(side, 0.84f, 0.55f, 0.12f), u, 0.29f};
            const VertexPX topB{point(side + 1, 0.84f, 0.55f, 0.12f), next, 0.29f};
            const float center = 0.5f * (u + next);
            triangle({{0.12f, 1.42f, 0.0f}, center, 0}, topB, topA);
            triangle(bottomA, topA, topB);
            triangle(bottomA, topB, bottomB);
            triangle(bottomA, bottomB, {{-0.11f, -1.31f, 0.0f}, center, 1});
        }
        return mesh;
    }

    constexpr int TextureWidth = 1536;
    constexpr int TextureHeight = 768;
    constexpr float StudioBackdrop = 9.0f;

    uint32_t CellHash(uint32_t x, uint32_t y)
    {
        uint32_t state = (x * 1973u + y * 9277u) * 747796405u + 2891336453u;
        state = ((state >> ((state >> 28) + 4)) ^ state) * 277803737u;
        return (state >> 22) ^ state;
    }

    float RandomCell(uint32_t x, uint32_t y)
    {
        return static_cast<float>(CellHash(x, y) & 0xffffu) / 65535.0f;
    }

    float TextureNoise(float u, float v, int columns, int rows)
    {
        const float x = u * columns;
        const float y = v * rows;
        const int column = static_cast<int>(x);
        const int row = static_cast<int>(y);
        const float fx = x - column;
        const float fy = y - row;
        const float sx = fx * fx * (3.0f - 2.0f * fx);
        const float sy = fy * fy * (3.0f - 2.0f * fy);
        const int next = (column + 1) % columns;
        const float top = RandomCell(column, row) * (1.0f - sx) + RandomCell(next, row) * sx;
        const float bottom = RandomCell(column, row + 1) * (1.0f - sx) + RandomCell(next, row + 1) * sx;
        return top * (1.0f - sy) + bottom * sy;
    }

    uint32_t Rgba(float red, float green, float blue)
    {
        const auto channel = [](float value)
        {
            return static_cast<uint32_t>(std::clamp(value, 0.0f, 255.0f) + 0.5f);
        };
        return 0xff000000u | (channel(blue) << 16) | (channel(green) << 8) | channel(red);
    }

    uint32_t TexturePixel(TextureShape shape, int x, int y)
    {
        const float u = static_cast<float>(x) / TextureWidth;
        const float v = static_cast<float>(y) / TextureHeight;
        const float grain = RandomCell(x, y) - 0.5f;
        switch (shape)
        {
        case CubePX:
        {
            const int row = static_cast<int>(v * 4.0f);
            const float column = u * 4.0f + (row % 2) * 0.5f;
            const int brick = static_cast<int>(column);
            const float bx = column - brick;
            const float by = v * 4.0f - row;
            const float broad = TextureNoise(u, v, 26, 26) - 0.5f;
            const float edge = std::min({bx, 1.0f - bx, by, 1.0f - by});
            const float joint = 0.020f + 0.016f * broad;
            if (edge < joint)
                return Rgba(151 + 21 * grain, 123 + 19 * grain, 99 + 18 * grain);
            const float variation = (RandomCell(brick % 4, row) - 0.5f) * 50.0f;
            const float weather = broad * 32.0f + grain * 12.0f;
            const float chipped = std::clamp((0.060f - edge) * 370.0f, 0.0f, 15.0f);
            return Rgba(173 + variation + weather + chipped, 76 + 0.65f * variation + weather,
                49 + 0.40f * variation + 0.65f * weather);
        }
        case PlanePX:
        {
            const float cx = u * 8.0f;
            const float cy = v * 8.0f;
            const int col = static_cast<int>(cx);
            const int row = static_cast<int>(cy);
            const float tx = cx - col;
            const float ty = cy - row;
            const float edge = std::min({tx, 1.0f - tx, ty, 1.0f - ty});
            if (edge < 0.023f)
                return Rgba(56 + 8 * grain, 72 + 8 * grain, 79 + 8 * grain);
            const float glaze = 17.0f * (TextureNoise(u, v, 30, 30) - 0.5f);
            const float border = edge > 0.075f && edge < 0.105f ? 20.0f : 0.0f;
            if ((row + col) % 2 == 0)
                return Rgba(28 + glaze + border, 111 + glaze + border, 134 + glaze + border);
            return Rgba(225 + glaze - border, 213 + glaze - border, 183 + glaze - border);
        }
        case SpherePX:
        {
            const float curve = 0.25f + 0.09f * std::sin(XM_2PI * u);
            const float seamDistance = std::min({std::abs(v - 0.5f), std::abs(v - curve),
                std::abs(v - (1.0f - curve)), std::abs(u - 0.5f) * 2.0f,
                std::min(u, 1.0f - u) * 2.0f});
            if (seamDistance < 0.0065f)
                return Rgba(27 + 10 * grain, 20 + 8 * grain, 22 + 7 * grain);
            const float pebble = TextureNoise(u, v, 430, 215) - 0.5f;
            const float leather = 32.0f * pebble + grain * 14.0f;
            const float bevel = std::clamp((0.012f - seamDistance) * 1450.0f, 0.0f, 8.0f);
            return Rgba(215 + leather + bevel, 105 + leather * 0.9f + bevel, 37 + leather * 0.6f);
        }
        case SkySpherePX:
        {
            const float broad = TextureNoise(u, v, 11, 7);
            const float wisps = TextureNoise(u, v, 49, 22);
            const float detail = TextureNoise(u, v, 97, 47);
            const float spiral = 0.59f + 0.12f * std::sin(XM_2PI * (u + 0.18f));
            const float offset = (v - spiral) * 12.0f + 0.8f * (wisps - 0.5f);
            const float haze = std::exp(-offset * offset)
                * (0.22f + 0.55f * broad + 0.23f * detail);
            const float cloud = std::max(0.0f, haze - 0.22f);
            const float teal = 0.5f + 0.5f * std::sin(XM_2PI * u);
            const float star = grain > 0.4984f
                ? (grain - 0.4984f) * 100000.0f : 0.0f;
            const float starX = u * 112.0f;
            const float starY = v * 56.0f;
            const int starCol = static_cast<int>(starX);
            const int starRow = static_cast<int>(starY);
            const float seed = RandomCell(starCol + 500, starRow);
            const float centerX = 0.30f + 0.40f * RandomCell(starCol, starRow + 600);
            const float centerY = 0.30f + 0.40f * RandomCell(starCol + 700, starRow);
            const float dx = starX - starCol - centerX;
            const float dy = starY - starRow - centerY;
            const float r2 = dx * dx + dy * dy;
            const float glow = seed > 0.94f
                ? 32.0f * std::exp(-50.0f * r2) + 215.0f * std::exp(-770.0f * r2)
                : 0.0f;
            return Rgba(7 + cloud * (124 - 47 * teal) + star * 0.81f + glow * 0.79f,
                11 + cloud * (64 + 64 * teal) + star * 0.91f + glow * 0.91f,
                25 + cloud * 176 + star + glow);
        }
        case PyramidPX:
        {
            const float stone = 0.65f * TextureNoise(u, v, 39, 26)
                + 0.35f * TextureNoise(u, v, 144, 96);
            if (v < 0.26f)
            {
                const float filigree = std::abs(std::sin(53.0f * u + 12.0f * v))
                    * std::abs(std::sin(37.0f * v));
                const float seam = v > 0.242f || std::abs(v - 0.20f) < 0.007f ? 27.0f : 0.0f;
                return Rgba(218 + 23 * filigree - seam, 157 + 44 * filigree - seam,
                    58 + 31 * stone - seam);
            }
            const float course = v * 10.0f;
            const int row = static_cast<int>(course);
            const float col = 9.0f * u + (row % 2) * 0.5f;
            const float joint = std::min(course - row, col - static_cast<int>(col));
            const float block = 31.0f * RandomCell(static_cast<int>(col), row);
            const float sand = 43.0f * stone + block + 12.0f * grain;
            if (joint < 0.042f)
                return Rgba(111 + sand, 87 + sand, 65 + sand * 0.75f);
            return Rgba(157 + sand, 113 + sand, 71 + sand * 0.75f);
        }
        case BarrelPX:
        {
            const float brushing = 32.0f * (RandomCell(17, y) - 0.5f) + grain * 8.0f;
            const float streak = 21.0f * (TextureNoise(u, v, 14, 96) - 0.5f);
            const float metal = 149.0f + brushing + streak;
            // Cobalt enamel strip with a thin signal-yellow border.
            if (v > 0.64f && v < 0.78f)
            {
                if (v < 0.653f || v > 0.767f)
                    return Rgba(219 + brushing, 175 + brushing, 72 + brushing);
                return Rgba(37 + streak, 70 + streak, 111 + brushing);
            }
            return Rgba(metal * 0.89f, metal * 0.97f, metal * 1.12f);
        }
        case CratePX:
        {
            const float edge = std::min({u, v, 1.0f - u, 1.0f - v});
            const bool frame = edge < 0.14f;
            const bool verticalGrain = frame && std::min(u, 1.0f - u) < std::min(v, 1.0f - v);
            const float grainU = verticalGrain ? v : u;
            const float grainV = verticalGrain ? u : v;
            const float pattern = 32.0f * (TextureNoise(grainU, grainV, 8, 130) - 0.5f)
                + 15.0f * std::sin(185.0f * grainV + 6.0f * TextureNoise(grainU, grainV, 5, 17))
                + 10.0f * grain;
            const float plank = v * 5.0f;
            const bool seam = !frame && plank - std::floor(plank) < 0.052f;
            const float boltX = std::min(u, 1.0f - u) - 0.07f;
            const float boltY = std::min(v, 1.0f - v) - 0.07f;
            const float d2 = boltX * boltX + boltY * boltY;
            if (d2 < 0.00022f)
                return Rgba(111 + 27 * grain, 115 + 27 * grain, 115 + 27 * grain);
            const float wood = pattern + (frame ? 23.0f : 0.0f) - (seam ? 49.0f : 0.0f);
            return Rgba(142 + wood, 86 + 0.78f * wood, 43 + 0.60f * wood);
        }
        case DonutPX:
        {
            const float icingLine = 0.095f + 0.04f * std::sin(XM_2PI * 7.0f * u);
            if (v < icingLine || v > 0.50f - icingLine)
            {
                const float bake = 28.0f * std::abs(std::sin(XM_2PI * v))
                    + 27.0f * TextureNoise(u, v, 53, 33) + 17.0f * grain;
                return Rgba(166 + bake, 104 + bake, 54 + 0.64f * bake);
            }
            const float sx = u * 92.0f;
            const float sy = v * 38.0f;
            const int col = static_cast<int>(sx);
            const int row = static_cast<int>(sy);
            const float angle = XM_2PI * RandomCell(col, row);
            const float px = sx - col - 0.48f;
            const float py = sy - row - 0.48f;
            const float along = px * std::cos(angle) + py * std::sin(angle);
            const float across = -px * std::sin(angle) + py * std::cos(angle);
            if (RandomCell(col + 600, row) > 0.37f
                && along * along / 0.10f + across * across / 0.012f < 1.0f)
            {
                constexpr uint32_t sprinkles[] = {0xff76efffu, 0xffede773u, 0xffffb097u, 0xffeeeefau};
                return sprinkles[CellHash(col, row + 600) % std::size(sprinkles)];
            }
            const float icing = 17.0f * TextureNoise(u, v, 36, 18);
            return Rgba(213 + icing, 79 + icing, 139 + icing);
        }
        case CrystalPX:
        {
            const float cloud = TextureNoise(u, v, 13, 9);
            const float bands = 0.5f + 0.5f * std::sin(53.0f * v + 16.0f * cloud);
            const float veil = std::pow(bands, 4.0f);
            const float core = (1.0f - v) * 0.75f + 0.25f * cloud;
            const float vein = std::abs(std::sin(28.0f * u + 63.0f * v + 10.0f * cloud));
            const float glint = vein > 0.997f ? 24.0f : 0.0f;
            return Rgba(61 + 67 * core + 28 * veil + glint,
                35 + 79 * core + 34 * veil + glint, 133 + 71 * core + 35 * veil + glint);
        }
        }
        return Rgba(0, 0, 0);
    }

    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> CreateTexture(TextureShape shape)
    {
        std::vector<uint32_t> pixels;
        pixels.reserve(TextureWidth * TextureHeight);
        for (int y = 0; y < TextureHeight; ++y)
            for (int x = 0; x < TextureWidth; ++x)
                pixels.push_back(TexturePixel(shape, x, y));

        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = TextureWidth;
        desc.Height = TextureHeight;
        desc.MipLevels = 1;
        desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_IMMUTABLE;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA data{};
        data.pSysMem = pixels.data();
        data.SysMemPitch = TextureWidth * sizeof(uint32_t);

        auto* device = GraphicsSystem::Get()->GetDevice();
        Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
        if (FAILED(device->CreateTexture2D(&desc, &data, texture.GetAddressOf())))
            throw std::runtime_error("Failed to create MeshPX texture");

        Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> view;
        if (FAILED(device->CreateShaderResourceView(texture.Get(), nullptr, view.GetAddressOf())))
            throw std::runtime_error("Failed to create MeshPX texture view");
        return view;
    }

}

void MeshBuilderState::Initialize()
{
    const MeshPC meshes[] = {
        CreateBox(1.0f, 1.0f, 1.0f),
        CreateBox(1.55f, 0.65f, 0.85f),
        CreatePyramid(),
        CreatePlane({-1.4f, 0, -1.4f}, {-1.4f, 0, 1.4f},
            {1.4f, 0, 1.4f}, {1.4f, 0, -1.4f}, teal),
        CreatePlane({-1.4f, -1.1f, 0}, {-1.4f, 1.1f, 0},
            {1.4f, 1.1f, 0}, {1.4f, -1.1f, 0}, violet),
        CreateCylinder(),
        CreateSphere()
    };
    static_assert(std::size(meshes) == std::tuple_size_v<decltype(mMeshes)>);
    for (size_t i = 0; i < mMeshes.size(); ++i)
    {
        const auto& mesh = meshes[i];
        mMeshes[i].Initialize(mesh.vertices.data(), sizeof(VertexPC),
            static_cast<uint32_t>(mesh.vertices.size()), mesh.indices.data(),
            static_cast<uint32_t>(mesh.indices.size()));
    }
    const MeshPX texturedMeshes[] = {
        CreateBoxPX(1.0f, 1.0f, 1.0f), CreatePlanePX(), CreateSpherePX(1.25f, false),
        CreateSpherePX(40.0f, true), CreatePyramidPX(), CreateBarrelPX(),
        CreateBoxPX(1.24f, 0.83f, 0.9f), CreateDonutPX(), CreateCrystalPX()
    };
    static_assert(std::size(texturedMeshes) == std::tuple_size_v<decltype(mTexturedMeshes)>);
    for (size_t i = 0; i < mTexturedMeshes.size(); ++i)
    {
        const auto& mesh = texturedMeshes[i];
        mTexturedMeshes[i].Initialize(mesh.vertices.data(), sizeof(VertexPX),
            static_cast<uint32_t>(mesh.vertices.size()), mesh.indices.data(),
            static_cast<uint32_t>(mesh.indices.size()));
        mTextures[i] = CreateTexture(static_cast<TextureShape>(i));
    }

    D3D11_SAMPLER_DESC sampler{};
    sampler.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampler.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    sampler.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampler.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampler.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sampler.MaxLOD = D3D11_FLOAT32_MAX;
    if (FAILED(GraphicsSystem::Get()->GetDevice()->CreateSamplerState(&sampler, mSampler.GetAddressOf())))
        throw std::runtime_error("Failed to create MeshPX texture sampler");

    mSelectedMesh = CubePX;
    mUseTexture = true;

    mCamera.Reset();
    mElapsed = 0.0f;
    mRotation = 0.0f;
    mAutoRotate = true;

    const auto shaderPath = GetShaderPath(L"HelloCube.fx");
    const auto textureShaderPath = GetShaderPath(L"MeshPX.fx");
    mTextureVertexShader.Initialize(textureShaderPath, VertexPX::Format);
    mTexturePixelShader.Initialize(textureShaderPath);
    mVertexShader.Initialize(shaderPath, VertexPC::Format);
    mPixelShader.Initialize(shaderPath);
    mTransformBuffer.Initialize();
    mTransformBuffer.BindVS(0);
    mTransformBuffer.BindPS(0);
    GraphicsSystem::Get()->SetClearColor({0.006f, 0.004f, 0.020f, 1.0f});
}

void MeshBuilderState::Terminate()
{
    ID3D11ShaderResourceView* noTexture = nullptr;
    ID3D11SamplerState* noSampler = nullptr;
    auto* context = GraphicsSystem::Get()->GetContext();
    context->PSSetShaderResources(0, 1, &noTexture);
    context->PSSetSamplers(0, 1, &noSampler);
    mSampler.Reset();
    for (auto& texture : mTextures)
        texture.Reset();
    for (auto& mesh : mTexturedMeshes)
        mesh.Terminate();
    mTexturePixelShader.Terminate();
    mTextureVertexShader.Terminate();
    mTransformBuffer.Terminate();
    mPixelShader.Terminate();
    mVertexShader.Terminate();
    for (auto& mesh : mMeshes)
        mesh.Terminate();
}

void MeshBuilderState::Update(float deltaTime)
{
    auto* input = InputSystem::Get();
    constexpr KeyCode colorKeys[] = {KeyCode::ONE, KeyCode::TWO, KeyCode::THREE,
        KeyCode::FOUR, KeyCode::FIVE, KeyCode::SIX, KeyCode::SEVEN};
    constexpr KeyCode textureKeys[] = {KeyCode::F1, KeyCode::F2, KeyCode::F3, KeyCode::F4,
        KeyCode::F5, KeyCode::F6, KeyCode::F7, KeyCode::F8, KeyCode::F9};
    static_assert(std::size(textureKeys) == std::tuple_size_v<decltype(mTexturedMeshes)>);
    for (size_t i = 0; i < std::size(colorKeys); ++i)
    {
        if (input->IsKeyPressed(colorKeys[i]))
        {
            mUseTexture = false;
            mSelectedMesh = i;
        }
    }
    for (size_t i = 0; i < std::size(textureKeys); ++i)
    {
        if (input->IsKeyPressed(textureKeys[i]))
        {
            mUseTexture = true;
            mSelectedMesh = i;
        }
    }
    deltaTime = std::clamp(deltaTime, 0.0f, 0.1f);
    mElapsed += deltaTime;
    if (input->IsKeyPressed(KeyCode::SPACE)) mAutoRotate = !mAutoRotate;
    if (mAutoRotate) mRotation += deltaTime * 0.36f;

    const float orbit = 1.7f * deltaTime;
    const float zoom = 3.0f * deltaTime;
    if (input->IsKeyDown(KeyCode::A) || input->IsKeyDown(KeyCode::LEFT))  mCamera.Orbit(-orbit, 0.0f);
    if (input->IsKeyDown(KeyCode::D) || input->IsKeyDown(KeyCode::RIGHT)) mCamera.Orbit( orbit, 0.0f);
    if (input->IsKeyDown(KeyCode::W) || input->IsKeyDown(KeyCode::UP))    mCamera.Orbit(0.0f,  orbit);
    if (input->IsKeyDown(KeyCode::S) || input->IsKeyDown(KeyCode::DOWN))  mCamera.Orbit(0.0f, -orbit);
    if (input->IsKeyDown(KeyCode::Q)) mCamera.Zoom(-zoom);
    if (input->IsKeyDown(KeyCode::E)) mCamera.Zoom( zoom);
    if (input->IsKeyPressed(KeyCode::R)) { mCamera.Reset(); mRotation = 0.0f; }
}

void MeshBuilderState::Render()
{
    auto* graphics = GraphicsSystem::Get();
    const XMMATRIX view = mCamera.GetViewMatrix();
    const XMMATRIX projection = mCamera.GetProjectionMatrix(graphics->GetBackBufferAspectRatio());
    const bool isSky = mUseTexture && mSelectedMesh == SkySpherePX;
    const bool isPlane = mUseTexture ? mSelectedMesh == PlanePX
        : mSelectedMesh == HorizontalPlane || mSelectedMesh == VerticalPlane;
    const bool isDonut = mUseTexture && mSelectedMesh == DonutPX;
    const float tilt = (isPlane || isSky) ? 0.0f : 0.10f * std::sin(mElapsed * 0.65f)
        + (isDonut ? -0.38f : 0.0f);
    const XMMATRIX world = XMMatrixRotationX(tilt) * XMMatrixRotationY(isSky ? 0.0f : mRotation);
    // HLSL uses row-vector multiplication with column-major constant packing.
    const auto bindTransform = [&](const XMMATRIX& model, float material)
    {
        const XMMATRIX worldView = model * view;
        TransformData constants{};
        XMStoreFloat4x4(&constants.worldViewProjection, XMMatrixTranspose(worldView * projection));
        XMStoreFloat4x4(&constants.worldView, XMMatrixTranspose(worldView));
        constants.effects = {mElapsed, 0.12f, 1.0f, material};
        constants.viewport = {static_cast<float>(graphics->GetBackBufferWidth()),
            static_cast<float>(graphics->GetBackBufferHeight()), 0.0f, 0.0f};
        mTransformBuffer.Update(constants);
    };
    mTransformBuffer.BindVS(0);
    mTransformBuffer.BindPS(0);

    auto* context = graphics->GetContext();
    if (mUseTexture)
    {
        mTextureVertexShader.Bind();
        mTexturePixelShader.Bind();
        if (!isSky)
        {
            bindTransform(XMMatrixIdentity(), StudioBackdrop);
            mTexturedMeshes[SkySpherePX].Render();
        }
        bindTransform(world, static_cast<float>(mSelectedMesh));
        context->PSSetShaderResources(0, 1, mTextures[mSelectedMesh].GetAddressOf());
        context->PSSetSamplers(0, 1, mSampler.GetAddressOf());
        mTexturedMeshes[mSelectedMesh].Render();
    }
    else
    {
        ID3D11ShaderResourceView* noTexture = nullptr;
        context->PSSetShaderResources(0, 1, &noTexture);
        bindTransform(world, 0.0f);
        mVertexShader.Bind();
        mPixelShader.Bind();
        mMeshes[mSelectedMesh].Render();
    }
}
