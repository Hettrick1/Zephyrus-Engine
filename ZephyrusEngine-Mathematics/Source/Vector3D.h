#pragma once
#include <cmath>
#include <string>
#include "Vector2D.h"

/// Represents a three-dimensional vector.
struct Vector3D
{
	float x, y, z;
	/// Constructs a zero vector.
	Vector3D() :x(0.0), y(0.0), z(0.0) {}
	/// Constructs a vector from its components.
	Vector3D(float pX, float pY, float pZ) : x(pX), y(pY), z(pZ) {}
	/// Constructs a vector with the same value on each component.
	Vector3D(float size) : x(size), y(size), z(size) {}
	//Vector3D(const btVector3& vec) : x(vec.x()), y(vec.y()), z(vec.z()) {}

	/// Sets the components of the vector.
	void Set(float xP, float yP, float zP);
	/// Returns the squared length of the vector.
	float LengthSq() const;
	/// Returns the length of the vector.
	float Length() const;
	/// Normalizes the vector.
	void Normalize();

	/// Returns a pointer to the components.
	float* GetAsFloatPtr()
	{
		return &x;
	}

	friend auto operator<=>(const Vector3D& a, const Vector3D& b) = default;

	/// Adds two vectors.
	friend Vector3D operator+(const Vector3D& a, const Vector3D& b)
	{
		return Vector3D(a.x + b.x, a.y + b.y, a.z + b.z);
	}

	/// Subtracts two vectors.
	friend Vector3D operator-(const Vector3D& a, const Vector3D& b)
	{
		return Vector3D(a.x - b.x, a.y - b.y, a.z - b.z);
	}

	/// Multiplies two vectors component by component.
	friend Vector3D operator*(const Vector3D& left, const Vector3D& right)
	{
		return Vector3D(left.x * right.x, left.y * right.y, left.z * right.z);
	}

	/// Multiplies a vector by a scalar.
	friend Vector3D operator*(const Vector3D& vec, float scalar)
	{
		return Vector3D(vec.x * scalar, vec.y * scalar, vec.z * scalar);
	}

	/// Multiplies a scalar by a vector.
	friend Vector3D operator*(float scalar, const Vector3D& vec)
	{
		return Vector3D(vec.x * scalar, vec.y * scalar, vec.z * scalar);
	}

	/// Divides two vectors component by component.
	friend Vector3D operator/(const Vector3D& left, const Vector3D& right)
	{
		return Vector3D(left.x / right.x, left.y / right.y, left.z / right.z);
	}

	/// Divides a vector by a scalar.
	friend Vector3D operator/(const Vector3D& vec, float scalar)
	{
		return Vector3D(vec.x / scalar, vec.y / scalar, vec.z / scalar);
	}

	/// Divides the vector by a scalar.
	Vector3D& operator/=(float scalar)
	{
		x /= scalar;
		y /= scalar;
		z /= scalar;
		return *this;
	}

	/// Multiplies the vector by a scalar.
	Vector3D& operator*=(float scalar)
	{
		x *= scalar;
		y *= scalar;
		z *= scalar;
		return *this;
	}

	/// Adds a vector.
	Vector3D& operator+=(const Vector3D& right)
	{
		x += right.x;
		y += right.y;
		z += right.z;
		return *this;
	}

	/// Subtracts a vector.
	Vector3D& operator-=(const Vector3D& right)
	{
		x -= right.x;
		y -= right.y;
		z -= right.z;
		return *this;
	}

	/// Negates the vector.
	Vector3D operator-()
	{
		Vector3D temp;
		temp.x = -x;
		temp.y = -y;
		temp.z = -z;
		return temp;
	}

	bool operator!=(const Vector3D& other) const
	{
		return x != other.x || y != other.y || z != other.z;
	}
	bool operator==(const Vector3D& other) const
	{
		return x == other.x && y == other.y && z == other.z;
	}

	/// Returns a normalized copy of a vector.
	static Vector3D Normalize(const Vector3D& vec)
	{
		Vector3D temp = vec;
		temp.Normalize();
		return temp;
	}

	/// Returns the dot product of two vectors.
	static float Dot(const Vector3D& a, const Vector3D& b)
	{
		return (a.x * b.x + a.y * b.y + a.z * b.z);
	}

	/// Returns the smallest components of two vectors.
	static Vector3D Min(const Vector3D& a, const Vector3D& b) {
		return Vector3D(std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z));
	}
	/// Returns the greatest components of two vectors.
	static Vector3D Max(const Vector3D& a, const Vector3D& b) {
		return Vector3D(std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z));
	}

	/// Returns the cross product of two vectors.
	static Vector3D Cross(const Vector3D& a, const Vector3D& b)
	{
		Vector3D temp;
		temp.x = a.y * b.z - a.z * b.y;
		temp.y = a.z * b.x - a.x * b.z;
		temp.z = a.x * b.y - a.y * b.x;
		return temp;
	}

	/// Checks whether the vector is equal to another one, within a tolerance.
	inline bool NearlyEquals(const Vector3D& other, float epsilon = 0.00001)
	{
		auto diff = *this - other;
		const bool returnValue = (std::abs(diff.x) < epsilon && std::abs(diff.y) < epsilon && std::abs(diff.z) < epsilon);
		return returnValue;
	}

	/// Checks whether the vector is equal to another one, within a tolerance.
	inline bool Equals(Vector3D& right)
	{
		if (x == right.x && y == right.y && z == right.z)
			return true;
		return false;
	}

	/// Returns the X and Y components.
	inline Vector2D xy()
	{
		return Vector2D(x, y);
	}

	/// Returns a copy of the vector with an offset added to Z.
	inline Vector3D AddZ(float zOffset)
	{
		return Vector3D(x, y, z + zOffset);
	}

	/// Returns a copy of the vector with an offset added to X.
	inline Vector3D AddX(float xOffset)
	{
		return Vector3D(x + xOffset, y, z);
	}

	/// Returns a copy of the vector with an offset added to Y.
	inline Vector3D AddY(float yOffset)
	{
		return Vector3D(x, y + yOffset, z);
	}

	/// Returns a copy of the vector with Z set to zero.
	inline Vector3D RemoveZ()
	{
		return Vector3D(x, y, 0.0f);
	}

	/// Returns a copy of the vector with X set to zero.
	inline Vector3D RemoveX()
	{
		return Vector3D(0.0f, y, z);
	}

	/// Returns a copy of the vector with Y set to zero.
	inline Vector3D RemoveY()
	{
		return Vector3D(x, 0.0f, z);
	}

	/// Returns a normalized copy of a vector.
	friend Vector3D Normalize(Vector3D temp) {
		return temp / temp.Length();
	}

	/// Clamps the vector between a minimum and a maximum.
	inline void Clamp(Vector3D& min, Vector3D& max) {
		if ((*this).x < min.x) (*this).x = min.x;
		if ((*this).x > max.x) (*this).x = max.x;

		if ((*this).y < min.y) (*this).y = min.y;
		if ((*this).y > max.y) (*this).y = max.y;

		if ((*this).z < min.z) (*this).z = min.z;
		if ((*this).z > max.z) (*this).z = max.z;
	}

	/// Returns a copy of a vector clamped between a minimum and a maximum.
	friend Vector3D Clamp(Vector3D temp, Vector3D& min, Vector3D& max) {
		if (temp.x < min.x) temp.x = min.x;
		if (temp.x > max.x) temp.x = max.x;

		if (temp.y < min.y) temp.y = min.y;
		if (temp.y > max.y) temp.y = max.y;

		if (temp.z < min.z) temp.z = min.z;
		if (temp.z > max.z) temp.z = max.z;

		return temp;
	}

	/// Returns the distance to another vector.
	inline float Distance(Vector3D& vec) const {
		return sqrt(((*this).x - vec.x) * ((*this).x - vec.x) + ((*this).y - vec.y) * ((*this).y - vec.y) + ((*this).z - vec.z) * ((*this).z - vec.z));
	}

	/// Returns the squared distance to another vector.
	inline float DistanceSquared(Vector3D& vec) const {
		return ((*this).x - vec.x) * ((*this).x - vec.x) + ((*this).y - vec.y) * ((*this).y - vec.y) + ((*this).z - vec.z) * ((*this).z - vec.z);
	}

	/// Returns the distance between two vectors.
	static float Distance(const Vector3D& a, const Vector3D& b) {
		return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z));
	}

	/// Converts the vector to a string.
	inline std::string ToString() {
		return "( " + std::to_string(x) + " , " + std::to_string(y) + " , " + std::to_string(z) + " )";
	}

	/// Interpolates linearly between two vectors.
	static Vector3D Lerp(const Vector3D& a, const Vector3D& b, float f)
	{
		return Vector3D(a + f * (b - a));
	}

	/// Reflects a vector about a normalized normal.
	static Vector3D Reflect(const Vector3D& v, const Vector3D& n)
	{
		return v - 2.0f * Vector3D::Dot(v, n) * n;
	}

	/// Transforms a vector by a matrix.
	static Vector3D Transform(Vector3D& vec, class Matrix4D& mat, float w = 1.0f);

	/// Transforms a vector by a matrix, then divides it by its W component.
	static Vector3D TransformWithPerspDiv(Vector3D& vec, class Matrix4D& mat, float w = 1.0f);

	/// Rotates a vector by a quaternion.
	static Vector3D Transform(const Vector3D& v, const class Quaternion& q);

	static const Vector3D zero;
	static const Vector3D unitX;
	static const Vector3D unitY;
	static const Vector3D unitZ;
	static const Vector3D negUnitX;
	static const Vector3D negUnitY;
	static const Vector3D negUnitZ;
	static const Vector3D infinity;
	static const Vector3D negInfinity;
};
