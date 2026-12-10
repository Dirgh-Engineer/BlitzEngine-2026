#include "Precompiled.h"
#include "EngineMath.h"

using namespace BlitzEngine::Math;

const Vector2 Vector2::Zero(0.0f);
const Vector2 Vector2::One(1.0f);
const Vector2 Vector2::XAxis(1.0f, 0.0f);
const Vector2 Vector2::YAxis(0.0f, 1.0f);

const Vector3 Vector3::Zero(0.0f);
const Vector3 Vector3::One(1.0f);
const Vector3 Vector3::XAxis(1.0f, 0.0f, 0.0f);
const Vector3 Vector3::YAxis(0.0f, 1.0f, 0.0f);
const Vector3 Vector3::ZAxis(0.0f, 0.0f, 1.0f);

const Matrix4 Matrix4::Zero(
	0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f);
const Matrix4 Matrix4::Identity;

const Quaternion Quaternion::Identity(0.0f, 0.0f, 0.0f, 1.0f);
const Quaternion Quaternion::Zero(0.0f, 0.0f, 0.0f, 0.0f);

void Quaternion::Conjugate() noexcept
{
	x = -x;
	y = -y;
	z = -z;
}

void Quaternion::Inverse() noexcept
{
	const float lengthSqr = MagnitudeSqr();
	Conjugate();
	if (lengthSqr > 0.0f)
	{
		*this = *this / lengthSqr;
	}
}

void Quaternion::Normalize() noexcept
{
	const float length = Magnitude();
	if (length > 0.0f)
	{
		*this = *this / length;
	}
}

float Quaternion::Magnitude() const noexcept
{
	return std::sqrt(MagnitudeSqr());
}

float Quaternion::MagnitudeSqr() const noexcept
{
	return x * x + y * y + z * z + w * w;
}

float Quaternion::Dot(const Quaternion& q) const noexcept
{
	return x * q.x + y * q.y + z * q.z + w * q.w;
}

Quaternion Quaternion::Conjugate(const Quaternion& q)
{
	return Quaternion(-q.x, -q.y, -q.z, q.w);
}

float Quaternion::Magnitude(const Quaternion& q)
{
	return q.Magnitude();
}

Quaternion Quaternion::Normalize(const Quaternion& q)
{
	Quaternion result = q;
	result.Normalize();
	return result;
}

Quaternion Quaternion::CreateFromAxisAngle(const Vector3& axis, float angle) noexcept
{
	const Vector3 n = Math::Normalize(axis);
	const float s = std::sin(angle * 0.5f);
	return Quaternion(n.x * s, n.y * s, n.z * s, std::cos(angle * 0.5f));
}

Quaternion Quaternion::CreateFromYawPitchRoll(float yaw, float pitch, float roll) noexcept
{
	// yaw turns around Y, pitch around X, roll around Z
	const float cy = std::cos(yaw * 0.5f), sy = std::sin(yaw * 0.5f);
	const float cp = std::cos(pitch * 0.5f), sp = std::sin(pitch * 0.5f);
	const float cr = std::cos(roll * 0.5f), sr = std::sin(roll * 0.5f);
	return Quaternion(
		cy * sp * cr + sy * cp * sr,
		sy * cp * cr - cy * sp * sr,
		cy * cp * sr - sy * sp * cr,
		cy * cp * cr + sy * sp * sr);
}

Quaternion Quaternion::CreateFromRotationMatrix(const Matrix4& m) noexcept
{
	// work from whichever of w, x, y, z is largest so the division stays well behaved
	const float trace = m._11 + m._22 + m._33;
	if (trace > 0.0f)
	{
		const float s = std::sqrt(trace + 1.0f) * 2.0f;	// 4w
		return Quaternion((m._23 - m._32) / s, (m._31 - m._13) / s, (m._12 - m._21) / s, s * 0.25f);
	}
	if (m._11 >= m._22 && m._11 >= m._33)
	{
		const float s = std::sqrt(1.0f + m._11 - m._22 - m._33) * 2.0f;	// 4x
		return Quaternion(s * 0.25f, (m._12 + m._21) / s, (m._13 + m._31) / s, (m._23 - m._32) / s);
	}
	if (m._22 >= m._33)
	{
		const float s = std::sqrt(1.0f + m._22 - m._11 - m._33) * 2.0f;	// 4y
		return Quaternion((m._12 + m._21) / s, s * 0.25f, (m._23 + m._32) / s, (m._31 - m._13) / s);
	}
	const float s = std::sqrt(1.0f + m._33 - m._11 - m._22) * 2.0f;	// 4z
	return Quaternion((m._13 + m._31) / s, (m._23 + m._32) / s, s * 0.25f, (m._12 - m._21) / s);
}

Quaternion Quaternion::Lerp(const Quaternion& q0, const Quaternion& q1, float t)
{
	return Normalize(q0 * (1.0f - t) + q1 * t);
}

Quaternion Quaternion::Slerp(const Quaternion& q0, const Quaternion& q1, float t)
{
	// q and -q are the same rotation; take the shorter way round
	float cosTheta = q0.Dot(q1);
	Quaternion end = q1;
	if (cosTheta < 0.0f)
	{
		cosTheta = -cosTheta;
		end = q1 * -1.0f;
	}

	// nearly the same rotation: the sine below would be zero, so a plain blend is accurate enough
	if (cosTheta > 0.9995f)
	{
		return Lerp(q0, end, t);
	}

	const float theta = std::acos(cosTheta);
	const float sinTheta = std::sin(theta);
	const float scale0 = std::sin((1.0f - t) * theta) / sinTheta;
	const float scale1 = std::sin(t * theta) / sinTheta;
	return q0 * scale0 + end * scale1;
}
