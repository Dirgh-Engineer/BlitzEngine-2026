#pragma once

// Adapted from XMath.h by Peter Chan.
namespace BlitzEngine::Math
{
struct Vector2
{
	float x, y;

	constexpr Vector2() noexcept : Vector2{ 0.0f } {}
	constexpr Vector2(float f) noexcept : Vector2{ f, f } {}
	constexpr Vector2(float x, float y) noexcept : x{ x }, y{ y } {}

	static Vector2 Zero()						{ return Vector2(); }
	static Vector2 One()						{ return Vector2(1.0f, 1.0f); }
	static Vector2 XAxis()						{ return Vector2(1.0f, 0.0f); }
	static Vector2 YAxis()						{ return Vector2(0.0f, 1.0f); }

	Vector2 operator-() const					{ return Vector2(-x, -y); }
	Vector2 operator+(const Vector2& rhs) const { return Vector2(x + rhs.x, y + rhs.y); }
	Vector2 operator-(const Vector2& rhs) const { return Vector2(x - rhs.x, y - rhs.y); }
	Vector2 operator*(float s) const			{ return Vector2(x * s, y * s); }
	Vector2 operator/(float s) const			{ return Vector2(x / s, y / s); }

	Vector2& operator+=(const Vector2& rhs)		{ x += rhs.x; y += rhs.y; return *this; }
	Vector2& operator-=(const Vector2& rhs)		{ x -= rhs.x; y -= rhs.y; return *this; }
	Vector2& operator*=(float s)				{ x *= s; y *= s; return *this; }
	Vector2& operator/=(float s)				{ x /= s; y /= s; return *this; }
};
}
