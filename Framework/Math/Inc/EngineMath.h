#pragma once

#include "Common.h"

#include "Constants.h"
#include "Vector2.h"
#include "Vector3.h"
#include "Vector4.h"
#include "Quaternion.h"
#include "Matrix4.h"

namespace BlitzEngine::Math
{
	inline float Sin(float radians) { return std::sin(radians); }
	inline float Cos(float radians) { return std::cos(radians); }

	template <class T>
	constexpr T Min(T a, T b)
	{
		return (a < b) ? a : b;
	}

	template <class T>
	constexpr T Max(T a, T b)
	{
		return (a > b) ? a : b;
	}

	template <class T>
	constexpr T Clamp(T value, T min, T max)
	{
		return Max(min, Min(max, value));
	}

	template <class T>
	constexpr T Lerp(T a, T b, float t)
	{
		return a + ((b - a) * t);
	}

	template <class T>
	constexpr T Abs(T value)
	{
		return (value >= 0) ? value : -value;
	}

	template <class T>
	constexpr T Sqr(T value)
	{
		return value * value;
	}

	constexpr float Dot(const Vector3& a, const Vector3& b)
	{
		return a.x * b.x + a.y * b.y + a.z * b.z;
	}

	constexpr float MagnitudeSqr(const Vector3& v)
	{
		return Dot(v, v);
	}

	inline float Magnitude(const Vector3& v)
	{
		return std::sqrt(MagnitudeSqr(v));
	}

	inline float DistanceSqr(const Vector3& a, const Vector3& b)
	{
		return MagnitudeSqr(a - b);
	}

	inline float Distance(const Vector3& a, const Vector3& b)
	{
		return Magnitude(a - b);
	}

	// a zero-length vector stays zero instead of turning into NaN
	inline Vector3 Normalize(const Vector3& v)
	{
		const float length = Magnitude(v);
		return (length > 0.0f) ? (v / length) : Vector3::Zero;
	}

	constexpr Vector3 Cross(const Vector3& a, const Vector3& b)
	{
		return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
	}

	// transforms a point: rotation, scale and translation all apply
	inline Vector3 TransformCoord(const Vector3& v, const Matrix4& m)
	{
		return {
			v.x * m._11 + v.y * m._21 + v.z * m._31 + m._41,
			v.x * m._12 + v.y * m._22 + v.z * m._32 + m._42,
			v.x * m._13 + v.y * m._23 + v.z * m._33 + m._43 };
	}

	// transforms a direction: translation is ignored
	inline Vector3 TransformNormal(const Vector3& v, const Matrix4& m)
	{
		return {
			v.x * m._11 + v.y * m._21 + v.z * m._31,
			v.x * m._12 + v.y * m._22 + v.z * m._32,
			v.x * m._13 + v.y * m._23 + v.z * m._33 };
	}

	inline Matrix4 Transpose(const Matrix4& m)
	{
		return Matrix4(
			m._11, m._21, m._31, m._41,
			m._12, m._22, m._32, m._42,
			m._13, m._23, m._33, m._43,
			m._14, m._24, m._34, m._44);
	}

	inline Matrix4 Matrix4::RotationAxis(const Vector3& axis, float rad)
	{
		const Vector3 u = Normalize(axis);
		const float c = std::cos(rad);
		const float s = std::sin(rad);
		const float t = 1.0f - c;
		return Matrix4(
			c + u.x * u.x * t, u.x * u.y * t + u.z * s, u.x * u.z * t - u.y * s, 0.0f,
			u.x * u.y * t - u.z * s, c + u.y * u.y * t, u.y * u.z * t + u.x * s, 0.0f,
			u.x * u.z * t + u.y * s, u.y * u.z * t - u.x * s, c + u.z * u.z * t, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f);
	}

	namespace Detail
	{
		// determinant of the 3x3 matrix left after removing one row and one column
		inline float Minor(const Matrix4& m, int row, int column)
		{
			float s[9];
			int count = 0;
			for (int r = 0; r < 4; ++r)
			{
				for (int c = 0; c < 4; ++c)
				{
					if (r != row && c != column)
					{
						s[count++] = m.v[r * 4 + c];
					}
				}
			}
			return s[0] * (s[4] * s[8] - s[5] * s[7])
				- s[1] * (s[3] * s[8] - s[5] * s[6])
				+ s[2] * (s[3] * s[7] - s[4] * s[6]);
		}
	}

	inline float Determinant(const Matrix4& m)
	{
		return m._11 * Detail::Minor(m, 0, 0) - m._12 * Detail::Minor(m, 0, 1)
			+ m._13 * Detail::Minor(m, 0, 2) - m._14 * Detail::Minor(m, 0, 3);
	}

	// transpose of the cofactor matrix; Inverse = Adjoint / Determinant
	inline Matrix4 Adjoint(const Matrix4& m)
	{
		Matrix4 result;
		for (int r = 0; r < 4; ++r)
		{
			for (int c = 0; c < 4; ++c)
			{
				const float sign = ((r + c) % 2 == 0) ? 1.0f : -1.0f;
				result.v[c * 4 + r] = sign * Detail::Minor(m, r, c);
			}
		}
		return result;
	}

	inline Matrix4 Inverse(const Matrix4& m)
	{
		const float determinant = Determinant(m);
		return Adjoint(m) * (1.0f / determinant);
	}

	inline Vector3 GetTranslation(const Matrix4& m)
	{
		return { m._41, m._42, m._43 };
	}

	inline Vector3 GetRight(const Matrix4& m)
	{
		return { m._11, m._12, m._13 };
	}

	inline Vector3 GetUp(const Matrix4& m)
	{
		return { m._21, m._22, m._23 };
	}

	inline Vector3 GetLook(const Matrix4& m)
	{
		return { m._31, m._32, m._33 };
	}

	inline Vector3 GetScale(const Matrix4& m)
	{
		return { Magnitude(GetRight(m)), Magnitude(GetUp(m)), Magnitude(GetLook(m)) };
	}
}
