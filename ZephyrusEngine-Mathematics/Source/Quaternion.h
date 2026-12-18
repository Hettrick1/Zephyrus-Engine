#pragma once

#include "Maths.h"
#include "Vector3D.h"

/// Represents a rotation.
class Quaternion
{
public:
	float x;
	float y;
	float z;
	float w;

	/// Constructs an identity quaternion.
	Quaternion()
	{
		*this = Quaternion::Identity;
	}

	/// Constructs a quaternion from its components, not from an axis and an angle.
	explicit Quaternion(float inX, float inY, float inZ, float inW);

	/// Constructs a quaternion from an axis and an angle.
	/// @param axis The axis, which must be normalized.
	/// @param angle The angle, in radians.
	explicit Quaternion(const Vector3D& axis, float angle);
	explicit Quaternion(const Vector3D& axis);

	/*btQuaternion ToBulletQuat() const
	{
		return btQuaternion(x, y, z, w);
	}*/

	/// Rotates a vector by a quaternion.
	friend Vector3D operator*(const Quaternion& q, const Vector3D& v)
	{
		Quaternion qv(0, v.x, v.y, v.z);
		Quaternion qr = q;
		qr.Normalize();

		Quaternion qvRotated = qr * qv * qr.ConjugateQuat();

		return Vector3D(qvRotated.x, qvRotated.y, qvRotated.z);
	}

	/// Multiplies two quaternions.
	friend Quaternion operator*(const Quaternion& q, const Quaternion& p)
	{
		float w = q.w * p.w - q.x * p.x - q.y * p.y - q.z * p.z;
		float x = q.w * p.x + q.x * p.w + q.y * p.z - q.z * p.y;
		float y = q.w * p.y - q.x * p.z + q.y * p.w + q.z * p.x;
		float z = q.w * p.z + q.x * p.y - q.y * p.x + q.z * p.w;

		return Quaternion(x, y, z, w);
	}

	/// Sets the components of the quaternion.
	void Set(float inX, float inY, float inZ, float inW);
	/// Conjugates the quaternion.
	void Conjugate();
	/// Normalizes the quaternion.
	void Normalize();

	/// Returns the conjugate of the quaternion.
	Quaternion ConjugateQuat();

	/// Returns the squared length of the quaternion.
	float LengthSqr() const
	{
		return (x * x + y * y + z * z + w * w);
	}

	/// Returns the length of the quaternion.
	float Length() const
	{
		return zpMaths::Sqrt(LengthSqr());
	}

	/// Converts the quaternion to Euler angles, in degrees.
	Vector3D ToEuler() const;

	/// Returns a normalized copy of a quaternion.
	static Quaternion Normalize(const Quaternion& q)
	{
		Quaternion retVal = q;
		retVal.Normalize();
		return retVal;
	}

	/// Interpolates linearly between two quaternions.
	static Quaternion Lerp(const Quaternion& a, const Quaternion& b, float f)
	{
		Quaternion retVal;
		retVal.x = zpMaths::Lerp(a.x, b.x, f);
		retVal.y = zpMaths::Lerp(a.y, b.y, f);
		retVal.z = zpMaths::Lerp(a.z, b.z, f);
		retVal.w = zpMaths::Lerp(a.w, b.w, f);
		retVal.Normalize();
		return retVal;
	}

	/// Returns the dot product of two quaternions.
	static float Dot(const Quaternion& a, const Quaternion& b)
	{
		return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
	}

	/// Interpolates spherically between two quaternions.
	static Quaternion Slerp(const Quaternion& a, const Quaternion& b, float f)
	{
		float rawCosm = Quaternion::Dot(a, b);

		float cosom = -rawCosm;
		if (rawCosm >= 0.0f)
		{
			cosom = rawCosm;
		}

		float scale0, scale1;

		if (cosom < 0.9999f)
		{
			const float omega = zpMaths::ACos(cosom);
			const float invSin = 1.f / zpMaths::Sin(omega);
			scale0 = zpMaths::Sin((1.f - f) * omega) * invSin;
			scale1 = zpMaths::Sin(f * omega) * invSin;
		}
		else
		{
			// Use linear interpolation if the quaternions
			// are collinear
			scale0 = 1.0f - f;
			scale1 = f;
		}

		if (rawCosm < 0.0f)
		{
			scale1 = -scale1;
		}

		Quaternion retVal;
		retVal.x = scale0 * a.x + scale1 * b.x;
		retVal.y = scale0 * a.y + scale1 * b.y;
		retVal.z = scale0 * a.z + scale1 * b.z;
		retVal.w = scale0 * a.w + scale1 * b.w;
		retVal.Normalize();
		return retVal;
	}

	/// Combines two rotations, q followed by p.
	static Quaternion Concatenate(const Quaternion& q, const Quaternion& p)
	{
		Quaternion retVal;

		// Vector component is:
		// ps * qv + qs * pv + pv x qv
		Vector3D qv(q.x, q.y, q.z);
		Vector3D pv(p.x, p.y, p.z);
		Vector3D newVec = p.w * qv + q.w * pv + Vector3D::Cross(pv, qv);
		retVal.x = newVec.x;
		retVal.y = newVec.y;
		retVal.z = newVec.z;

		// Scalar component is:
		// ps * qs - pv . qv
		retVal.w = p.w * q.w - Vector3D::Dot(pv, qv);

		return retVal;
	}

	/// Converts the quaternion to a column-major matrix.
	class Matrix4D AsMatrix() const;

	/// Converts the quaternion to a row-major matrix.
	class Matrix4DRow AsMatrixRow() const;

	/// The identity quaternion.
	static const Quaternion Identity;

};