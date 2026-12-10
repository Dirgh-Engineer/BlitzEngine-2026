#pragma once

#include "Vector3.h"
#include "Quaternion.h"

namespace BlitzEngine::Math
{
	// Row-major, row-vector convention (v * M), left-handed. Translation lives in row 4.
	struct Matrix4
	{
		union
		{
			struct
			{
				float _11, _12, _13, _14;
				float _21, _22, _23, _24;
				float _31, _32, _33, _34;
				float _41, _42, _43, _44;
			};
			std::array<float, 16> v;
		};

		constexpr Matrix4() noexcept
			: Matrix4(
				1.0f, 0.0f, 0.0f, 0.0f,
				0.0f, 1.0f, 0.0f, 0.0f,
				0.0f, 0.0f, 1.0f, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f)
		{
		}

		constexpr Matrix4(
			float _11, float _12, float _13, float _14,
			float _21, float _22, float _23, float _24,
			float _31, float _32, float _33, float _34,
			float _41, float _42, float _43, float _44) noexcept
			: _11(_11), _12(_12), _13(_13), _14(_14)
			, _21(_21), _22(_22), _23(_23), _24(_24)
			, _31(_31), _32(_32), _33(_33), _34(_34)
			, _41(_41), _42(_42), _43(_43), _44(_44)
		{
		}

		const static Matrix4 Zero;
		const static Matrix4 Identity;

		static Matrix4 Translation(float x, float y, float z)
		{
			return Matrix4(
				1.0f, 0.0f, 0.0f, 0.0f,
				0.0f, 1.0f, 0.0f, 0.0f,
				0.0f, 0.0f, 1.0f, 0.0f,
				x, y, z, 1.0f);
		}

		static Matrix4 Translation(const Vector3& t)
		{
			return Translation(t.x, t.y, t.z);
		}

		static Matrix4 RotationAxis(const Vector3& axis, float rad);

		static Matrix4 RotationX(float rad)
		{
			const float c = std::cos(rad);
			const float s = std::sin(rad);
			return Matrix4(
				1.0f, 0.0f, 0.0f, 0.0f,
				0.0f, c, s, 0.0f,
				0.0f, -s, c, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f);
		}

		static Matrix4 RotationY(float rad)
		{
			const float c = std::cos(rad);
			const float s = std::sin(rad);
			return Matrix4(
				c, 0.0f, -s, 0.0f,
				0.0f, 1.0f, 0.0f, 0.0f,
				s, 0.0f, c, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f);
		}

		static Matrix4 RotationZ(float rad)
		{
			const float c = std::cos(rad);
			const float s = std::sin(rad);
			return Matrix4(
				c, s, 0.0f, 0.0f,
				-s, c, 0.0f, 0.0f,
				0.0f, 0.0f, 1.0f, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f);
		}

		static Matrix4 MatrixRotationQuaternion(const Quaternion& q)
		{
			const float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
			const float xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
			const float wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;
			return Matrix4(
				1.0f - 2.0f * (yy + zz), 2.0f * (xy + wz), 2.0f * (xz - wy), 0.0f,
				2.0f * (xy - wz), 1.0f - 2.0f * (xx + zz), 2.0f * (yz + wx), 0.0f,
				2.0f * (xz + wy), 2.0f * (yz - wx), 1.0f - 2.0f * (xx + yy), 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f);
		}

		static Matrix4 Scaling(float s)
		{
			return Scaling(s, s, s);
		}

		static Matrix4 Scaling(float sx, float sy, float sz)
		{
			return Matrix4(
				sx, 0.0f, 0.0f, 0.0f,
				0.0f, sy, 0.0f, 0.0f,
				0.0f, 0.0f, sz, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f);
		}

		static Matrix4 Scaling(const Vector3& s)
		{
			return Scaling(s.x, s.y, s.z);
		}

		constexpr Matrix4 operator-() const
		{
			return Matrix4(
				-_11, -_12, -_13, -_14,
				-_21, -_22, -_23, -_24,
				-_31, -_32, -_33, -_34,
				-_41, -_42, -_43, -_44);
		}

		constexpr Matrix4 operator+(const Matrix4& r) const
		{
			return Matrix4(
				_11 + r._11, _12 + r._12, _13 + r._13, _14 + r._14,
				_21 + r._21, _22 + r._22, _23 + r._23, _24 + r._24,
				_31 + r._31, _32 + r._32, _33 + r._33, _34 + r._34,
				_41 + r._41, _42 + r._42, _43 + r._43, _44 + r._44);
		}

		constexpr Matrix4 operator-(const Matrix4& r) const
		{
			return Matrix4(
				_11 - r._11, _12 - r._12, _13 - r._13, _14 - r._14,
				_21 - r._21, _22 - r._22, _23 - r._23, _24 - r._24,
				_31 - r._31, _32 - r._32, _33 - r._33, _34 - r._34,
				_41 - r._41, _42 - r._42, _43 - r._43, _44 - r._44);
		}

		constexpr Matrix4 operator*(const Matrix4& r) const
		{
			return Matrix4(
				_11 * r._11 + _12 * r._21 + _13 * r._31 + _14 * r._41,
				_11 * r._12 + _12 * r._22 + _13 * r._32 + _14 * r._42,
				_11 * r._13 + _12 * r._23 + _13 * r._33 + _14 * r._43,
				_11 * r._14 + _12 * r._24 + _13 * r._34 + _14 * r._44,

				_21 * r._11 + _22 * r._21 + _23 * r._31 + _24 * r._41,
				_21 * r._12 + _22 * r._22 + _23 * r._32 + _24 * r._42,
				_21 * r._13 + _22 * r._23 + _23 * r._33 + _24 * r._43,
				_21 * r._14 + _22 * r._24 + _23 * r._34 + _24 * r._44,

				_31 * r._11 + _32 * r._21 + _33 * r._31 + _34 * r._41,
				_31 * r._12 + _32 * r._22 + _33 * r._32 + _34 * r._42,
				_31 * r._13 + _32 * r._23 + _33 * r._33 + _34 * r._43,
				_31 * r._14 + _32 * r._24 + _33 * r._34 + _34 * r._44,

				_41 * r._11 + _42 * r._21 + _43 * r._31 + _44 * r._41,
				_41 * r._12 + _42 * r._22 + _43 * r._32 + _44 * r._42,
				_41 * r._13 + _42 * r._23 + _43 * r._33 + _44 * r._43,
				_41 * r._14 + _42 * r._24 + _43 * r._34 + _44 * r._44);
		}

		constexpr Matrix4 operator*(float s) const
		{
			return Matrix4(
				_11 * s, _12 * s, _13 * s, _14 * s,
				_21 * s, _22 * s, _23 * s, _24 * s,
				_31 * s, _32 * s, _33 * s, _34 * s,
				_41 * s, _42 * s, _43 * s, _44 * s);
		}

		constexpr Matrix4 operator/(float s) const
		{
			return *this * (1.0f / s);
		}

		constexpr Matrix4& operator+=(const Matrix4& r)
		{
			*this = *this + r;
			return *this;
		}
	};
}
