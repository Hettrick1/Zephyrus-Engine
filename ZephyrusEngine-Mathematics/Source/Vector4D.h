#pragma once

#include "Vector3D.h"

/// Represents a four-dimensional vector.
class Vector4D
{
	friend class Matrix4D;

public:
	float x;
	float y;
	float z;
	float w;

	/// Constructs a zero vector.
	Vector4D()
		:x(0.0f)
		, y(0.0f)
		, z(0.0f)
		, w(0.0f)
	{
	}

	/// Constructs a vector from its components.
	explicit Vector4D(float inX, float inY, float inZ, float inW)
		:x(inX)
		, y(inY)
		, z(inZ)
		, w(inW)
	{
	}
	/// Constructs a vector with the same value on each component.
	explicit Vector4D(float in)
		:x(in)
		, y(in)
		, z(in)
		, w(in)
	{
	}
	/// Constructs a vector from a vector and a W component.
	explicit Vector4D(Vector3D in, float x = 1.0f)
		:x(in.x)
		, y(in.y)
		, z(in.z)
		, w(x)
	{
	}

	/// Returns the squared length of the vector.
	float LengthSqr() const;
	/// Returns the length of the vector.
	float Length() const;
	/// Normalizes the vector.
	void Normalize();

	/// Returns a pointer to the components.
	const float* GetAsFloatPtr() const
	{
		return reinterpret_cast<const float*>(&x);
	}

	/// Sets the four components of the vector.
	void Set(float inX, float inY, float inZ, float inW)
	{
		x = inX;
		y = inY;
		z = inZ;
		w = inW;
	}

	/// Returns the X, Y and Z components.
	inline Vector3D xyz() const
	{
		return Vector3D(x, y, z);
	}

	/// Returns the component at an index.
	float& operator[](int i)
	{
		return *(reinterpret_cast<float*>(&x) + i);
	}

	/// Adds two vectors.
	friend Vector4D operator+(const Vector4D& a, const Vector4D& b)
	{
		return Vector4D(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
	}

	/// Subtracts two vectors.
	friend Vector4D operator-(const Vector4D& a, const Vector4D& b)
	{
		return Vector4D(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w);
	}

	/// Multiplies two vectors component by component.
	friend Vector4D operator*(const Vector4D& left, const Vector4D& right)
	{
		return Vector4D(left.x * right.x, left.y * right.y, left.z * right.z, left.w * right.w);
	}

	/// Multiplies a vector by a scalar.
	friend Vector4D operator*(const Vector4D& vec, float scalar)
	{
		return Vector4D(vec.x * scalar, vec.y * scalar, vec.z * scalar, vec.w * scalar);
	}

	/// Multiplies a scalar by a vector.
	friend Vector4D operator*(float scalar, const Vector4D& vec)
	{
		return Vector4D(vec.x * scalar, vec.y * scalar, vec.z * scalar, vec.w * scalar);
	}

	/// Divides two vectors component by component.
	friend Vector4D operator/(const Vector4D& left, const Vector4D& right)
	{
		return Vector4D(left.x / right.x, left.y / right.y, left.z / right.z, left.w / right.w);
	}

	/// Divides a vector by a scalar.
	friend Vector4D operator/(const Vector4D& vec, float scalar)
	{
		return Vector4D(vec.x / scalar, vec.y / scalar, vec.z / scalar, vec.w / scalar);
	}

	/// Divides the vector by a scalar.
	Vector4D& operator/=(float scalar)
	{
		x /= scalar;
		y /= scalar;
		z /= scalar;
		w /= scalar;
		return *this;
	}

	/// Multiplies the vector by a scalar.
	Vector4D& operator*=(float scalar)
	{
		x *= scalar;
		y *= scalar;
		z *= scalar;
		w *= scalar;
		return *this;
	}

	/// Adds a vector.
	Vector4D& operator+=(const Vector4D& right)
	{
		x += right.x;
		y += right.y;
		z += right.z;
		w += right.w;
		return *this;
	}

	/// Subtracts a vector.
	Vector4D& operator-=(const Vector4D& right)
	{
		x -= right.x;
		y -= right.y;
		z -= right.z;
		w -= right.w;
		return *this;
	}

	/// Returns a normalized copy of a vector.
	static Vector4D Normalize(const Vector4D& vec)
	{
		Vector4D temp = vec;
		temp.Normalize();
		return temp;
	}

	/// Returns the dot product of the X, Y, and Z components.
	static float Dot(const Vector4D& a, const Vector4D& b)
	{
		return (a.x * b.x + a.y * b.y + a.z * b.z);
	}

	/// Returns the cross product of the X, Y, and Z components.
	static Vector4D Cross(const Vector4D& a, const Vector4D& b)
	{
		Vector4D temp;
		temp.x = a.y * b.z - a.z * b.y;
		temp.y = a.z * b.x - a.x * b.z;
		temp.z = a.x * b.y - a.y * b.x;
		return temp;
	}

	/// Interpolates linearly between two vectors.
	static Vector4D Lerp(const Vector4D& a, const Vector4D& b, float f)
	{
		return Vector4D(a + f * (b - a));
	}

	/// Reflects a vector about a normalized normal.
	static Vector4D Reflect(const Vector4D& v, const Vector4D& n)
	{
		return v - 2.0f * Vector4D::Dot(v, n) * n;
	}
};
