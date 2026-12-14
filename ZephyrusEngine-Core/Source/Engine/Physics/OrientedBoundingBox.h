#pragma once

#include "Vector3D.h"
#include "Matrix4DRow.h"
#include <cmath>

namespace Zephyrus::Physics
{
    /// Represents a box that can be rotated.
    struct OrientedBoundingBox
    {
        /// Constructs an oriented bounding box.
        OrientedBoundingBox(const Vector3D& pCenter, const Vector3D& pHalfExtents, const Matrix4DRow& pRotation)
            : Center(pCenter), HalfExtents(pHalfExtents), AxisX(pRotation.GetXAxis()), AxisY(pRotation.GetYAxis()), AxisZ(pRotation.GetZAxis())
        {}

        Vector3D Center;
        Vector3D HalfExtents;

        Vector3D AxisX;
        Vector3D AxisY;
        Vector3D AxisZ;

        /// Checks whether a point is inside the box.
        bool IsPointInOBB(const Vector3D& pPoint) const
        {
            Vector3D localPos(pPoint.x - Center.x, pPoint.y - Center.y, pPoint.z - Center.z);

            float localX = Vector3D::Dot(localPos, AxisX);
            float localY = Vector3D::Dot(localPos, AxisY);
            float localZ = Vector3D::Dot(localPos, AxisZ);

            if (std::abs(localX) > HalfExtents.x) return false;
            if (std::abs(localY) > HalfExtents.y) return false;
            if (std::abs(localZ) > HalfExtents.z) return false;

            return true;
        }
    };
}