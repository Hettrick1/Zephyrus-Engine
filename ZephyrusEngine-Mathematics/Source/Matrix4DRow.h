#pragma once

#include <memory.h>
#include "Vector3D.h"
#include "Quaternion.h"

/// Represents a 4x4 matrix stored in row-major order.
class Matrix4DRow
{
public:
	float mat[4][4];

	/// Constructs an identity matrix.
	Matrix4DRow()
	{
		*this = Matrix4DRow::Identity;
	}

	/// Constructs a matrix from 16 values.
	explicit Matrix4DRow(float inMat[4][4])
	{
		memcpy(mat, inMat, 16 * sizeof(float));

	}

	/// The tolerance used to compare two matrices.
	float EPSILON = 1e-6f;

	/// Checks whether two matrices are equal, within EPSILON.
	bool operator==(const Matrix4DRow& other) const
	{
		for (int i = 0; i < 4; ++i)
		{
			for (int j = 0; j < 4; ++j)
			{
				if (std::fabs(mat[i][j] - other.mat[i][j]) > EPSILON)
				{
					return false;
				}
			}
		}
		return true;
	}

	friend auto operator<=>(const Matrix4DRow& a, const Matrix4DRow& b) = default;

	/// Checks whether two matrices are different.
	bool operator!=(const Matrix4DRow& other) const
	{
		return !(*this == other);
	}

	/// Returns a pointer to the 16 values.
	const float* GetAsConstFloatPtr() const
	{
		auto retu = reinterpret_cast<const float*>(&mat[0][0]);
		return retu;
	}

	/// Returns a pointer to the 16 values.
	float* GetAsFloatPtr()
	{
		float* retu = &mat[0][0];
		return retu;
	}

	/// Multiplies two matrices.
	friend Matrix4DRow operator*(const Matrix4DRow& a, const Matrix4DRow& b)
	{
		Matrix4DRow retVal;
		// row 0
		retVal.mat[0][0] =
			a.mat[0][0] * b.mat[0][0] +
			a.mat[0][1] * b.mat[1][0] +
			a.mat[0][2] * b.mat[2][0] +
			a.mat[0][3] * b.mat[3][0];

		retVal.mat[0][1] =
			a.mat[0][0] * b.mat[0][1] +
			a.mat[0][1] * b.mat[1][1] +
			a.mat[0][2] * b.mat[2][1] +
			a.mat[0][3] * b.mat[3][1];

		retVal.mat[0][2] =
			a.mat[0][0] * b.mat[0][2] +
			a.mat[0][1] * b.mat[1][2] +
			a.mat[0][2] * b.mat[2][2] +
			a.mat[0][3] * b.mat[3][2];

		retVal.mat[0][3] =
			a.mat[0][0] * b.mat[0][3] +
			a.mat[0][1] * b.mat[1][3] +
			a.mat[0][2] * b.mat[2][3] +
			a.mat[0][3] * b.mat[3][3];

		// row 1
		retVal.mat[1][0] =
			a.mat[1][0] * b.mat[0][0] +
			a.mat[1][1] * b.mat[1][0] +
			a.mat[1][2] * b.mat[2][0] +
			a.mat[1][3] * b.mat[3][0];

		retVal.mat[1][1] =
			a.mat[1][0] * b.mat[0][1] +
			a.mat[1][1] * b.mat[1][1] +
			a.mat[1][2] * b.mat[2][1] +
			a.mat[1][3] * b.mat[3][1];

		retVal.mat[1][2] =
			a.mat[1][0] * b.mat[0][2] +
			a.mat[1][1] * b.mat[1][2] +
			a.mat[1][2] * b.mat[2][2] +
			a.mat[1][3] * b.mat[3][2];

		retVal.mat[1][3] =
			a.mat[1][0] * b.mat[0][3] +
			a.mat[1][1] * b.mat[1][3] +
			a.mat[1][2] * b.mat[2][3] +
			a.mat[1][3] * b.mat[3][3];

		// row 2
		retVal.mat[2][0] =
			a.mat[2][0] * b.mat[0][0] +
			a.mat[2][1] * b.mat[1][0] +
			a.mat[2][2] * b.mat[2][0] +
			a.mat[2][3] * b.mat[3][0];

		retVal.mat[2][1] =
			a.mat[2][0] * b.mat[0][1] +
			a.mat[2][1] * b.mat[1][1] +
			a.mat[2][2] * b.mat[2][1] +
			a.mat[2][3] * b.mat[3][1];

		retVal.mat[2][2] =
			a.mat[2][0] * b.mat[0][2] +
			a.mat[2][1] * b.mat[1][2] +
			a.mat[2][2] * b.mat[2][2] +
			a.mat[2][3] * b.mat[3][2];

		retVal.mat[2][3] =
			a.mat[2][0] * b.mat[0][3] +
			a.mat[2][1] * b.mat[1][3] +
			a.mat[2][2] * b.mat[2][3] +
			a.mat[2][3] * b.mat[3][3];

		// row 3
		retVal.mat[3][0] =
			a.mat[3][0] * b.mat[0][0] +
			a.mat[3][1] * b.mat[1][0] +
			a.mat[3][2] * b.mat[2][0] +
			a.mat[3][3] * b.mat[3][0];

		retVal.mat[3][1] =
			a.mat[3][0] * b.mat[0][1] +
			a.mat[3][1] * b.mat[1][1] +
			a.mat[3][2] * b.mat[2][1] +
			a.mat[3][3] * b.mat[3][1];

		retVal.mat[3][2] =
			a.mat[3][0] * b.mat[0][2] +
			a.mat[3][1] * b.mat[1][2] +
			a.mat[3][2] * b.mat[2][2] +
			a.mat[3][3] * b.mat[3][2];

		retVal.mat[3][3] =
			a.mat[3][0] * b.mat[0][3] +
			a.mat[3][1] * b.mat[1][3] +
			a.mat[3][2] * b.mat[2][3] +
			a.mat[3][3] * b.mat[3][3];

		return retVal;
	}

	Matrix4DRow& operator*=(const Matrix4DRow& right)
	{
		*this = *this * right;
		return *this;
	}

	/// Inverts the matrix.
	/// This operation is slow.
	void Invert();

	/// Returns the translation of the matrix.
	Vector3D GetTranslation() const
	{
		return Vector3D(mat[3][0], mat[3][1], mat[3][2]);
	}

	/// Transforms a vector, without the translation.
	Vector3D TransformVector(const Vector3D& vec) const
	{
		return Vector3D(
			mat[0][0] * vec.x + mat[1][0] * vec.y + mat[2][0] * vec.z,
			mat[0][1] * vec.x + mat[1][1] * vec.y + mat[2][1] * vec.z,
			mat[0][2] * vec.x + mat[1][2] * vec.y + mat[2][2] * vec.z
		);
	}

	/// Transforms a point, with the translation.
	Vector3D TransformPoint(const Vector3D& point) const
	{
		Vector3D result;
		result.x = mat[0][0] * point.x +mat[1][0] * point.y + mat[2][0] * point.z + mat[3][0];
		result.y = mat[0][1] * point.x +mat[1][1] * point.y + mat[2][1] * point.z + mat[3][1];
		result.z = mat[0][2] * point.x +mat[1][2] * point.y + mat[2][2] * point.z + mat[3][2];
		return result;
	}

	/// Returns the normalized X axis of the matrix.
	Vector3D GetXAxis() const
	{
		return Vector3D::Normalize(Vector3D(mat[0][0], mat[0][1], mat[0][2]));
	}

	/// Returns the normalized Y axis of the matrix.
	Vector3D GetYAxis() const
	{
		return Vector3D::Normalize(Vector3D(mat[1][0], mat[1][1], mat[1][2]));
	}

	/// Returns the normalized Z axis of the matrix.
	Vector3D GetZAxis() const
	{
		return Vector3D::Normalize(Vector3D(mat[2][0], mat[2][1], mat[2][2]));
	}

	/// Returns the scale of the matrix on each axis.
	Vector3D GetScale() const
	{
		Vector3D retVal;
		retVal.x = Vector3D(mat[0][0], mat[0][1], mat[0][2]).Length();
		retVal.y = Vector3D(mat[1][0], mat[1][1], mat[1][2]).Length();
		retVal.z = Vector3D(mat[2][0], mat[2][1], mat[2][2]).Length();
		return retVal;
	}

	/// Returns a copy of a matrix without its translation.
	static Matrix4DRow DeleteTranslation(const Matrix4DRow& matrix)
	{
		float temp[4][4] =
		{
			{ matrix.mat[0][0], matrix.mat[0][1], matrix.mat[0][2], matrix.mat[0][3]},
			{ matrix.mat[1][0], matrix.mat[1][1], matrix.mat[1][2], matrix.mat[1][3]},
			{ matrix.mat[2][0], matrix.mat[2][1], matrix.mat[2][2], matrix.mat[2][3]},
			{ 0.0f, 0.0f, 0.0f, 1.0f }
		};
		return Matrix4DRow(temp);
	}

	/// Creates a scale matrix from three scales.
	static Matrix4DRow CreateScale(float xScale, float yScale, float zScale)
	{
		float temp[4][4] =
		{
			{ xScale, 0.0f, 0.0f, 0.0f },
			{ 0.0f, yScale, 0.0f, 0.0f },
			{ 0.0f, 0.0f, zScale, 0.0f },
			{ 0.0f, 0.0f, 0.0f, 1.0f }
		};
		return Matrix4DRow(temp);
	}

	/// Creates a scale matrix from a vector.
	static Matrix4DRow CreateScale(const Vector3D& scaleVector)
	{
		return CreateScale(scaleVector.x, scaleVector.y, scaleVector.z);
	}

	/// Creates a uniform scale matrix.
	static Matrix4DRow CreateScale(float scale)
	{
		return CreateScale(scale, scale, scale);
	}

	/// Creates a rotation matrix around the X axis.
	/// @param theta The angle, in radians.
	static Matrix4DRow CreateRotationX(float theta)
	{
		float temp[4][4] =
		{
			{ 1.0f, 0.0f, 0.0f , 0.0f },
			{ 0.0f, zpMaths::Cos(theta), -zpMaths::Sin(theta), 0.0f },
			{ 0.0f, zpMaths::Sin(theta), zpMaths::Cos(theta), 0.0f },
			{ 0.0f, 0.0f, 0.0f, 1.0f },
		};
		return Matrix4DRow(temp);
	}

	/// Creates a rotation matrix around the Y axis.
	/// @param theta The angle, in radians.
	static Matrix4DRow CreateRotationY(float theta)
	{
		float temp[4][4] =
		{
			{ zpMaths::Cos(theta), 0.0f, zpMaths::Sin(theta), 0.0f },
			{ 0.0f, 1.0f, 0.0f, 0.0f },
			{ -zpMaths::Sin(theta), 0.0f, zpMaths::Cos(theta), 0.0f },
			{ 0.0f, 0.0f, 0.0f, 1.0f },
		};
		return Matrix4DRow(temp);
	}

	/// Creates a rotation matrix around the Z axis.
	/// @param theta The angle, in radians.
	static Matrix4DRow CreateRotationZ(float theta)
	{
		float temp[4][4] =
		{
			{ zpMaths::Cos(theta), -zpMaths::Sin(theta), 0.0f, 0.0f },
			{ zpMaths::Sin(theta), zpMaths::Cos(theta), 0.0f, 0.0f },
			{ 0.0f, 0.0f, 1.0f, 0.0f },
			{ 0.0f, 0.0f, 0.0f, 1.0f },
		};
		return Matrix4DRow(temp);
	}

	/// Creates a translation matrix.
	static Matrix4DRow CreateTranslation(const Vector3D& trans)
	{
		float temp[4][4] =
		{
			{ 1.0f, 0.0f, 0.0f, 0.0f },
			{ 0.0f, 1.0f, 0.0f, 0.0f },
			{ 0.0f, 0.0f, 1.0f, 0.0f },
			{ trans.x, trans.y, trans.z, 1.0f }
		};
		return Matrix4DRow(temp);
	}

	/// Creates a simple view projection matrix from a screen size.
	static Matrix4DRow CreateSimpleViewProj(float width, float height)
	{
		float temp[4][4] =
		{
			{ 2.0f / width, 0.0f, 0.0f, 0.0f },
			{ 0.0f, 2.0f / height, 0.0f, 0.0f },
			{ 0.0f, 0.0f, 1.0f, 0.0f },
			{ 0.0f, 0.0f, 1.0f, 1.0f }
		};
		return Matrix4DRow(temp);
	}

	/// Creates a rotation matrix from a quaternion.
	static Matrix4DRow CreateFromQuaternion(const Quaternion& q)
	{
		float mat[4][4];

		mat[0][0] = 1.0f - 2.0f * q.y * q.y - 2.0f * q.z * q.z;
		mat[0][1] = 2.0f * q.x * q.y + 2.0f * q.w * q.z;
		mat[0][2] = 2.0f * q.x * q.z - 2.0f * q.w * q.y;
		mat[0][3] = 0.0f;

		mat[1][0] = 2.0f * q.x * q.y - 2.0f * q.w * q.z;
		mat[1][1] = 1.0f - 2.0f * q.x * q.x - 2.0f * q.z * q.z;
		mat[1][2] = 2.0f * q.y * q.z + 2.0f * q.w * q.x;
		mat[1][3] = 0.0f;

		mat[2][0] = 2.0f * q.x * q.z + 2.0f * q.w * q.y;
		mat[2][1] = 2.0f * q.y * q.z - 2.0f * q.w * q.x;
		mat[2][2] = 1.0f - 2.0f * q.x * q.x - 2.0f * q.y * q.y;
		mat[2][3] = 0.0f;

		mat[3][0] = 0.0f;
		mat[3][1] = 0.0f;
		mat[3][2] = 0.0f;
		mat[3][3] = 1.0f;

		return Matrix4DRow(mat);
	}

	/// Creates a view matrix that looks from an eye to a target.
	static Matrix4DRow CreateLookAt(const Vector3D& eye, const Vector3D& target, const Vector3D& up)
	{
		Vector3D zaxis = Vector3D::Normalize(target - eye);
		Vector3D xaxis = Vector3D::Normalize(Vector3D::Cross(up, zaxis));
		Vector3D yaxis = Vector3D::Normalize(Vector3D::Cross(zaxis, xaxis));
		Vector3D trans;
		trans.x = -Vector3D::Dot(xaxis, eye);
		trans.y = -Vector3D::Dot(yaxis, eye);
		trans.z = -Vector3D::Dot(zaxis, eye);

		float temp[4][4] =
		{
			{ xaxis.x, yaxis.x, zaxis.x, 0.0f },
			{ xaxis.y, yaxis.y, zaxis.y, 0.0f },
			{ xaxis.z, yaxis.z, zaxis.z, 0.0f },
			{ trans.x, trans.y, trans.z, 1.0f }
		};
		return Matrix4DRow(temp);
	}

	/// Creates an orthographic projection matrix.
	static Matrix4DRow CreateOrtho(float width, float height, float near, float far)
	{
		float temp[4][4] =
		{
			{ 1.0f / width, 0.0f, 0.0f, 0.0f },
			{ 0.0f, 1.0f / height, 0.0f, 0.0f },
			{ 0.0f, 0.0f, -2.0f / (far - near), 0.0f },
			{ 0.0f, 0.0f, (far + near) / (near - far), 1.0f }
		};
		return Matrix4DRow(temp);
	}

	/// Creates a perspective projection matrix from a vertical field of view.
	/// @param fovY The field of view, in degrees.
	static Matrix4DRow CreatePerspectiveFOV(float fovY, float width, float height, float near, float far)
	{
		float aspect = width / height;
		float yScale = zpMaths::Cot(zpMaths::ToRad(fovY) / 2.0f);
		float xScale = yScale / aspect;

		float temp[4][4] =
		{
			{ xScale, 0.0f, 0.0f, 0.0f },
			{ 0.0f, yScale, 0.0f, 0.0f },
			{ 0.0f, 0.0f, far / (far - near), 1.0f },
			{ 0.0f, 0.0f, -near * far / (far - near), 0.0f }
		};
		return Matrix4DRow(temp);
	}

	/// Creates a perspective projection matrix from a horizontal field of view.
	/// @param fovX The field of view, in degrees.
	static Matrix4DRow CreatePerspectiveFovX(float fovX, float width, float height, float near, float far)
	{
		float aspect = width / height;

		float FovXRad = zpMaths::ToRad(fovX);

		float fovY = 2.0f * atan(tan(FovXRad * 0.5f) / aspect);

		float yScale = 1.0f / tan(fovY / 2.0f);
		float xScale = yScale / aspect;

		float temp[4][4] =
		{
			{ xScale, 0.0f, 0.0f, 0.0f },
			{ 0.0f, yScale, 0.0f, 0.0f },
			{ 0.0f, 0.0f, far / (far - near), 1.0f },
			{ 0.0f, 0.0f, -near * far / (far - near), 0.0f }
		};

		return Matrix4DRow(temp);
	}

	/// Creates a perspective projection matrix from the frustum planes.
	static Matrix4DRow CreatePerspective(float left, float right, float bottom, float top, float near, float far)
	{
		float temp[4][4] =
		{
			{ 2 * near / (right - left), 0.0f, 0.0f, 0.0f },
			{ 0.0f, 2 * near / (top - bottom), 0.0f, 0.0f },
			{ (right + left) / (right - left), (top + bottom) / (top - bottom), (far + near) / (near - far), -1.0f },
			{ 0.0f, 0.0f, 2 * near * far / (near - far), 0.0f }
		};
		return Matrix4DRow(temp);
	}

	/// Returns the rotation of the matrix as a quaternion.
	Quaternion GetRotation() const
	{
		Vector3D xAxis(mat[0][0], mat[0][1], mat[0][2]);
		Vector3D yAxis(mat[1][0], mat[1][1], mat[1][2]);
		Vector3D zAxis(mat[2][0], mat[2][1], mat[2][2]);

		xAxis.Normalize();
		yAxis.Normalize();
		zAxis.Normalize();

		float trace = xAxis.x + yAxis.y + zAxis.z;
		Quaternion q;

		if (trace > 0.0f)
		{
			float s = sqrtf(trace + 1.0f) * 2.0f; // s = 4 * qw
			q.w = 0.25f * s;
			q.x = (yAxis.z - zAxis.y) / s;
			q.y = (zAxis.x - xAxis.z) / s;
			q.z = (xAxis.y - yAxis.x) / s;
		}
		else if (xAxis.x > yAxis.y && xAxis.x > zAxis.z)
		{
			float s = sqrtf(1.0f + xAxis.x - yAxis.y - zAxis.z) * 2.0f;
			q.w = (yAxis.z - zAxis.y) / s;
			q.x = 0.25f * s;
			q.y = (yAxis.x + xAxis.y) / s;
			q.z = (zAxis.x + xAxis.z) / s;
		}
		else if (yAxis.y > zAxis.z)
		{
			float s = sqrtf(1.0f + yAxis.y - xAxis.x - zAxis.z) * 2.0f;
			q.w = (zAxis.x - xAxis.z) / s;
			q.x = (yAxis.x + xAxis.y) / s;
			q.y = 0.25f * s;
			q.z = (zAxis.y + yAxis.z) / s;
		}
		else
		{
			float s = sqrtf(1.0f + zAxis.z - xAxis.x - yAxis.y) * 2.0f;
			q.w = (xAxis.y - yAxis.x) / s;
			q.x = (zAxis.x + xAxis.z) / s;
			q.y = (zAxis.y + yAxis.z) / s;
			q.z = 0.25f * s;
		}

		return q;
	}

	/// Returns the transpose of a matrix.
	static Matrix4DRow Transposed(const Matrix4DRow& matrix)
	{
		float temp[4][4];
		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 4; j++)
			{
				temp[i][j] = matrix.mat[j][i];
			}
		}
		return Matrix4DRow(temp);
	}

	/// The identity matrix.
	static const Matrix4DRow Identity;
};