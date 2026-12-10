#pragma once

namespace BlitzEngine::Math
{
	struct Vector4
	{
		// the same four numbers can be read as a position (xyzw) or a color (rgba)
		union { float x; float r; };
		union { float y; float g; };
		union { float z; float b; };
		union { float w; float a; };

		constexpr Vector4() noexcept : Vector4(0.0f) {}
		explicit constexpr Vector4(float f) noexcept : Vector4(f, f, f, f) {}
		constexpr Vector4(float x, float y, float z, float w) noexcept : x(x), y(y), z(z), w(w) {}

		constexpr Vector4 operator-() const { return { -x, -y, -z, -w }; }
		constexpr Vector4 operator+(const Vector4& o) const { return { x + o.x, y + o.y, z + o.z, w + o.w }; }
		constexpr Vector4 operator-(const Vector4& o) const { return { x - o.x, y - o.y, z - o.z, w - o.w }; }
		constexpr Vector4 operator*(float s) const { return { x * s, y * s, z * s, w * s }; }
		constexpr Vector4 operator/(float s) const { return { x / s, y / s, z / s, w / s }; }

		constexpr Vector4& operator+=(const Vector4& o) { x += o.x; y += o.y; z += o.z; w += o.w; return *this; }
		constexpr Vector4& operator-=(const Vector4& o) { x -= o.x; y -= o.y; z -= o.z; w -= o.w; return *this; }
		constexpr Vector4& operator*=(float s) { x *= s; y *= s; z *= s; w *= s; return *this; }
		constexpr Vector4& operator/=(float s) { x /= s; y /= s; z /= s; w /= s; return *this; }
	};
}
