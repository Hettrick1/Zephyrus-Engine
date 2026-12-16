#pragma once

#include "Vector3D.h"
#include "Quaternion.h"
#include "btBulletDynamicsCommon.h"

namespace Zephyrus::Physics
{
    /// Converts a vector to a Bullet vector.
    inline btVector3 ToBtVec3(const Vector3D& pVector) 
    {
        return btVector3{ pVector.x, pVector.y, pVector.z };
    }

    /// Converts a Bullet vector to a vector.
    inline Vector3D FromBtVec3(const btVector3& pVector) 
    {
        return Vector3D{ pVector.x(), pVector.y(), pVector.z() };
    }

    /// Converts a quaternion to a Bullet quaternion.
    inline btQuaternion ToBtQuat(const Quaternion& pQuaternion) 
    {
        return btQuaternion{ pQuaternion.x, pQuaternion.y, pQuaternion.z, pQuaternion.w };
    }

    /// Converts a Bullet quaternion to a quaternion.
    inline Quaternion FromBtQuat(const btQuaternion& pQuaternion) 
    {
        return Quaternion{ pQuaternion.x(), pQuaternion.y(), pQuaternion.z(), pQuaternion.w() };
    }
}