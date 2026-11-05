#pragma once

// Adapted from XMath.h by Peter Chan.
namespace BlitzEngine::Math
{
struct Vector3
{
	float x, y, z;

	constexpr Vector3() noexcept : Vector3{ 0.0f } {}
	constexpr Vector3(float f) noexcept : Vector3{ f, f, f } {}
	constexpr Vector3(float x, float y, float z) noexcept : x{ x }, y{ y }, z{ z } {}

	static Vector3 Zero()						{ return Vector3(); }
	static Vector3 One()						{ return Vector3(1.0f, 1.0f, 1.0f); }
	static Vector3 XAxis()						{ return Vector3(1.0f, 0.0f, 0.0f); }
	static Vector3 YAxis()						{ return Vector3(0.0f, 1.0f, 0.0f); }
	static Vector3 ZAxis()						{ return Vector3(0.0f, 0.0f, 1.0f); }

	Vector3 operator-() const					{ return Vector3(-x, -y, -z); }
	Vector3 operator+(const Vector3& rhs) const	{ return Vector3(x + rhs.x, y + rhs.y, z + rhs.z); }
	Vector3 operator-(const Vector3& rhs) const	{ return Vector3(x - rhs.x, y - rhs.y, z - rhs.z); }
	Vector3 operator*(float s) const			{ return Vector3(x * s, y * s, z * s); }
	Vector3 operator/(float s) const			{ return Vector3(x / s, y / s, z / s); }

	Vector3& operator+=(const Vector3& rhs)		{ x += rhs.x; y += rhs.y; z += rhs.z; return *this; }
	Vector3& operator-=(const Vector3& rhs)		{ x -= rhs.x; y -= rhs.y; z -= rhs.z; return *this; }
	Vector3& operator*=(float s)				{ x *= s; y *= s; z *= s; return *this; }
	Vector3& operator/=(float s)				{ x /= s; y /= s; z /= s; return *this; }
};
}
