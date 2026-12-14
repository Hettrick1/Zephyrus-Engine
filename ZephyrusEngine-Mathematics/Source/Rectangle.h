#pragma once

#include "Vector2D.h"

/// Represents a rectangle in two dimensions.
struct Rectangle2D
{
    /// Constructs an empty rectangle.
    Rectangle2D() = default;
    Vector2D Position{ 0 };
    Vector2D Dimensions{ 0 };

    bool operator==(const Rectangle2D& other) const
    {
        return Position.x == other.Position.x &&
            Position.y == other.Position.y &&
            Dimensions.x == other.Dimensions.x &&
            Dimensions.y == other.Dimensions.y;
    }

    bool operator!=(const Rectangle2D& other) const
    {
        return !(*this == other);
    }

    static const Rectangle2D Null;

    /// Checks whether a point is inside the rectangle.
    /// The maximum edges are excluded.
    /// @param precision The tolerance added on each side of the rectangle.
    inline bool IsPointInside(const Vector2D& pos, float precision = 0.0f) const
    {
        if (pos.x >= Position.x - precision && pos.x < Position.x + Dimensions.x + precision && pos.y >= Position.y - precision && pos.y < Position.y + Dimensions.y + precision)
        {
            return true;
        }
        return false;
    }

};
