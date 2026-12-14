#include "pch.h"
#include "Transform.h"
#include "Actor.h"
#include "Log.h"

namespace Zephyrus::ActorComponent
{
    Transform::Transform(Actor* pOwner, const Vector3D& pPosition, const Vector3D& pSize, const Quaternion& pRotation)
        : mOwner(pOwner), mPosition(pPosition), mSize(pSize), mRotation(pRotation)
    {
    }

    Transform::Transform()
        : mPosition(0), mSize(1), mRotation(0, 0)
    {

    }

    void Transform::SetPosition(const Vector3D& newPosition)
    {
        mPosition = newPosition;
        mNeedsToUpdate = true;
    }

    void Transform::Translate(const Vector3D& pTranslation)
    {
        mPosition += pTranslation;
        mNeedsToUpdate = true;
    }

    void Transform::SetSize(const Vector3D& newSize)
    {
        mSize = newSize;
        mNeedsToUpdate = true;
    }

    void Transform::SetRotation(const Quaternion& newRotation)
    {
        mRotation = newRotation;
        mNeedsToUpdate = true;
    }

    void Transform::SetOwner(Actor* pOwner)
    {
        mOwner = pOwner;
    }

    void Transform::RotateX(float pAngle)
    {
        float piAngle = zpMaths::ToRad(pAngle);
        mPitch += pAngle;
        Quaternion newX(Vector3D::unitX, piAngle);
        mRotation = Quaternion::Concatenate(newX, mRotation);
        mNeedsToUpdate = true;
    }

    void Transform::RotateY(float pAngle)
    {
        float piAngle = zpMaths::ToRad(pAngle);
        mRoll += pAngle;
        Quaternion newY(Vector3D::unitY, piAngle);
        mRotation = Quaternion::Concatenate(newY, mRotation);
        mNeedsToUpdate = true;
    }

    void Transform::RotateZ(float pAngle)
    {
        float piAngle = zpMaths::ToRad(pAngle);
        mYaw += pAngle;
        Quaternion newZ(Vector3D::unitZ, piAngle);
        mRotation = Quaternion::Concatenate(newZ, mRotation);
        mNeedsToUpdate = true;
    }

    void Transform::computeWorldTransform()
    {
        mWorldTransform = Matrix4DRow::CreateScale(mSize);
        mWorldTransform *= Matrix4DRow::CreateFromQuaternion(mRotation);
        mWorldTransform *= Matrix4DRow::CreateTranslation(mPosition);

        mNeedsToUpdate = false;
    }
}


