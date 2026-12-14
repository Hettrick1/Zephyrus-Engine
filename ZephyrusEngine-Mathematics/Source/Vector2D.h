#pragma once
#include <cmath>
#include <string>

/// Represents a two-dimensional vector.
struct Vector2D
{
	float x, y;

	/// Constructs a zero vector.
	Vector2D() :x(0), y(0) {}
	/// Constructs a vector from its components.
	Vector2D(float pX, float pY) : x(pX), y(pY) {}
	/// Constructs a vector from its components.
	Vector2D(int pX, int pY) : x(static_cast<float>(pX)), y(static_cast<float>(pY)) {}
	/// Constructs a vector from its components.
	Vector2D(unsigned int pX, unsigned int pY) : x(static_cast<float>(pX)), y(static_cast<float>(pY)) {}
	/// Constructs a vector with the same value on each component.
	Vector2D(float size) : x(size), y(size) {}

	static const Vector2D Zero, One, UnitX, UnitY;

	/// Adds a vector.
	inline void operator += (Vector2D& right) {
		x += right.x;
		y += right.y;
	}
	/// Adds a vector.
	inline void operator += (const Vector2D& right) {
		x += right.x;
		y += right.y;
	}
	/// Subtracts a vector.
	inline void operator -= (Vector2D& right) {
		x -= right.x;
		y -= right.y;
	}
	/// Multiplies the vector by a scalar.
	inline void operator *= (float scalar) {
		x *= scalar;
		y *= scalar;
	}
	/// Divides the vector by a scalar.
	inline void operator /= (float scalar) {
		x /= scalar;
		y /= scalar;
	}
	/// Sets both components to a scalar.
	inline void operator = (float scalar) {
		x = scalar;
		y = scalar;
	}
	/// Adds two vectors.
	friend Vector2D operator + (const Vector2D& left, const Vector2D& right) {
		return { left.x + right.x, left.y + right.y };
	}
	/// Subtracts two vectors.
	friend Vector2D operator - (const Vector2D& left, const Vector2D& right) {
		return { left.x - right.x, left.y - right.y };
	}
	/// Multiplies a vector by a scalar.
	friend Vector2D operator * (const Vector2D& left, float scalar) {
		return { left.x * scalar, left.y * scalar };
	}
	/// Multiplies a scalar by a vector.
	friend Vector2D operator * (float scalar, const Vector2D& right) {
		return { scalar * right.x, scalar * right.y };
	}
	/// Multiplies two vectors component by component.
	friend Vector2D operator * (const Vector2D& left, const Vector2D& right) {
		return { left.x * right.x, left.y * right.y };
	}
	/// Divides a vector by a scalar.
	friend Vector2D operator / (const Vector2D& left, float scalar) {
		return { left.x / scalar, left.y / scalar };
	}
	/// Divides a scalar by each component of a vector.
	friend Vector2D operator / (float scalar, const Vector2D& right) {
		return { scalar / right.x, scalar / right.y };
	}
	friend bool operator == (Vector2D& left, Vector2D& right) {
		if (left.x == right.x && left.y == right.y) {
			return true;
		}
		else {
			return false;
		}
	}
	friend bool operator != (Vector2D& left, Vector2D& right) {
		if (left.x == right.x && left.y == right.y) {
			return false;
		}
		else {
			return true;
		}
	}

	/// Returns the length of the vector.
	float Length() const {
		float sum = (x * x) + (y * y);
		return sqrt(sum);
	}
	/// Normalizes the vector.
	inline void Normalize() {
		(*this) /= Length();
	}
	/// Returns a normalized copy of a vector.
	friend Vector2D Normalize(Vector2D temp) {
		return temp / temp.Length();
	}
	/// Returns the dot product of two vectors.
	friend float Dot(Vector2D& left, Vector2D& right) {
		return left.x * right.x + left.y * right.y;
	}
	/// Clamps the vector between a minimum and a maximum.
	inline void Clamp(Vector2D& min, Vector2D& max) {
		if (x < min.x) x = min.x;
		if (x > max.x) x = max.x;

		if (y < min.y) y = min.y;
		if (y > max.y) y = max.y;
	}
	/// Clamps another vector between a minimum and a maximum.
	inline void Clamp(Vector2D& temp, Vector2D& min, Vector2D& max) {
		if (temp.x < min.x) temp.x = min.x;
		if (temp.x > max.x) temp.x = max.x;

		if (temp.y < min.y) temp.y = min.y;
		if (temp.y > max.y) temp.y = max.y;
	}

	/// Returns the distance to another vector.
	inline float Distance(const Vector2D& vec) const {
		return sqrt((x - vec.x) * (x - vec.x) + (y - vec.y) * (y - vec.y));
	}

	/// Returns the squared distance to another vector.
	inline float DistanceSquared(const Vector2D& vec) const {
		return (x - vec.x) * (x - vec.x) + (y - vec.y) * (y - vec.y);
	}

	/// Checks whether the vector is equal to another one, within a tolerance.
	inline bool NearlyEquals(const Vector2D& other, float epsilon = 0.00001)
	{
		auto diff = *this - other;
		const bool returnValue = (std::abs(diff.x) < epsilon && std::abs(diff.y) < epsilon);
		return returnValue;
	}

	/// Checks whether the vector is equal to another one, within a tolerance.
	inline bool Equals(Vector2D& right) 
	{
		if (x == right.x && y == right.y) return true;
		else return false;
	}

	/// Converts the vector to a string.
	inline std::string ToString() {
		return "( " + std::to_string(x) + " , " + std::to_string(y) + " )";
	}
};

