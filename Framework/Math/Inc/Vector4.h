#pragma once

// Adapted from XMath.h by Peter Chan.
namespace BlitzEngine::Math
{
struct Vector4
{
	union { float x; float r; };
	union { float y; float g; };
	union { float z; float b; };
	union { float w; float a; };

	constexpr Vector4() noexcept : Vector4{ 0.0f } {}
	constexpr Vector4(float f) noexcept : Vector4{ f, f, f, f } {}
	constexpr Vector4(float x, float y, float z, float w) noexcept : x{ x }, y{ y }, z{ z }, w{ w } {}
	
	Vector4 operator-() const					{ return Vector4(-x, -y, -z, -w); }
	Vector4 operator+(const Vector4& rhs) const	{ return Vector4(x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w); }
	Vector4 operator-(const Vector4& rhs) const	{ return Vector4(x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w); }
	Vector4 operator*(const Vector4& rhs) const { return Vector4(x * rhs.x, y * rhs.y, z * rhs.z, w * rhs.w); }
	Vector4 operator*(float s) const			{ return Vector4(x * s, y * s, z * s, w * s); }
	Vector4 operator/(float s) const			{ return Vector4(x / s, y / s, z / s, w / s); }

	Vector4& operator+=(const Vector4& rhs)		{ x += rhs.x; y += rhs.y; z += rhs.z; w += rhs.w; return *this; }
	Vector4& operator-=(const Vector4& rhs)		{ x -= rhs.x; y -= rhs.y; z -= rhs.z; w -= rhs.w; return *this; }
	Vector4& operator*=(const Vector4& rhs)		{ x *= rhs.x; y *= rhs.y; z *= rhs.z; w *= rhs.w; return *this; }
	Vector4& operator*=(float s)				{ x *= s; y *= s; z *= s; w *= s; return *this; }
	Vector4& operator/=(float s)				{ x /= s; y /= s; z /= s; w /= s; return *this; }
};
}
