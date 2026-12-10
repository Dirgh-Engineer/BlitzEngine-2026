#pragma once

#include "Vector3.h"

namespace BlitzEngine::Math
{
	struct Matrix4;

	// A rotation stored as (x, y, z) = axis * sin(half angle), w = cos(half angle).
	struct Quaternion
	{
		float x, y, z, w;

		Quaternion() = default;
		constexpr Quaternion(float x, float y, float z, float w) noexcept : x(x), y(y), z(z), w(w) {}

		bool operator==(const Quaternion& q) const { return x == q.x && y == q.y && z == q.z && w == q.w; }
		bool operator!=(const Quaternion& q) const { return !(*this == q); }

		Quaternion operator+(const Quaternion& rhs) const { return Quaternion(x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w); }
		Quaternion operator*(float s) const { return Quaternion(x * s, y * s, z * s, w * s); }
		Quaternion operator/(float s) const { return Quaternion(x / s, y / s, z / s, w / s); }

		static const Quaternion Identity;
		static const Quaternion Zero;

		// these change the quaternion in place
		void Conjugate() noexcept;
		void Inverse() noexcept;
		void Normalize() noexcept;

		float Magnitude() const noexcept;
		float MagnitudeSqr() const noexcept;
		float Dot(const Quaternion& q) const noexcept;

		// these return a new quaternion
		static Quaternion Conjugate(const Quaternion& q);
		static float Magnitude(const Quaternion& q);
		static Quaternion Normalize(const Quaternion& q);

		static Quaternion CreateFromAxisAngle(const Vector3& axis, float angle) noexcept;
		static Quaternion CreateFromYawPitchRoll(float yaw, float pitch, float roll) noexcept;
		static Quaternion CreateFromRotationMatrix(const Matrix4& m) noexcept;

		static Quaternion Lerp(const Quaternion& q0, const Quaternion& q1, float t);
		static Quaternion Slerp(const Quaternion& q0, const Quaternion& q1, float t);
	};
}
