#pragma once

#include "Vector3D.h"
#include "Quaternion.h"
#include "Matrix4D.h"
#include "Matrix4DRow.h"
#include "Maths.h"

/**
 * @brief Component that manages the position, size, and rotation of an Actor.
 * Provides transformation utilities and world transform computation.
 */
namespace Zephyrus::ActorComponent
{
	class Actor;
}

namespace Zephyrus::ActorComponent
{
	/// Represents the position, size, and rotation of an actor.
	class Transform
	{
	private:
		Vector3D mPosition;
		Vector3D mSize;
		Quaternion mRotation;
		Matrix4DRow mWorldTransform = Matrix4DRow::Identity;
		Actor* mOwner = nullptr;
		/// Whether the world transform needs to be computed again. TODO : This is not used for now.
		bool mNeedsToUpdate = false;
		float mRoll = 0.0f, mPitch = 0.0f, mYaw = 0.0f;

	public:
		/// Constructs a transform.
		Transform(Actor* pOwner, const Vector3D& pPosition = 0, const Vector3D& pSize = 1, const Quaternion& pRotation = Quaternion(0, 0));
		/// Constructs a transform.
		Transform();

		/// Sets the position.
		void SetPosition(const Vector3D& pNewPosition);
		/// Moves the position by a translation.
		void Translate(const Vector3D& pTranslation);
		/// Sets the size.
		void SetSize(const Vector3D& pNewSize);
		/// Sets the rotation.
		void SetRotation(const Quaternion& pNewRotation);
		/// Sets the owner of the transform.
		void SetOwner(Actor* pOwner);

		/// Rotates the transform around the X axis, in degrees.
		void RotateX(float pAngle);
		/// Rotates the transform around the Y axis, in degrees.
		void RotateY(float pAngle);
		/// Rotates the transform around the Z axis, in degrees.
		void RotateZ(float pAngle);

		/// Returns the pitch angle, in degrees.
		float Pitch() const { return mPitch; }
		/// Returns the roll angle, in degrees.
		float Roll() const { return mRoll; }
		/// Returns the yaw angle, in degrees.
		float Yaw() const { return mYaw; }
		/// Computes the world transform matrix.
		void ComputeWorldTransform();

		/// Returns the position.
		inline Vector3D GetPosition() const { return mPosition; }
		/// Returns the size.
		inline Vector3D GetSize() const { return mSize; }
		/// Returns the rotation.
		inline Quaternion GetRotation() const { return mRotation; }
		/// Returns the world transform matrix.
		inline Matrix4DRow GetWorldTransform() const { return mWorldTransform; }
		/// Returns the right vector.
		inline Vector3D Right() const { return Vector3D(-mRotation.AsMatrixRow().mat[0][0], -mRotation.AsMatrixRow().mat[1][0], -mRotation.AsMatrixRow().mat[2][0]); }
		/// Returns the forward vector.
		inline Vector3D Forward() const { return Vector3D(mRotation.AsMatrixRow().mat[0][1], mRotation.AsMatrixRow().mat[1][1], mRotation.AsMatrixRow().mat[2][1]); }
		/// Returns the up vector.
		inline Vector3D Up() const { return Vector3D(mRotation.AsMatrixRow().mat[0][2], mRotation.AsMatrixRow().mat[1][2], mRotation.AsMatrixRow().mat[2][2]); }
	};

}
