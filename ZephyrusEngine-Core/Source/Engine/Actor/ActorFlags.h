#pragma once

#include <cstdint>

namespace Zephyrus::ActorFlags
{
    /// Defines the bit flags of an actor.
    enum Flags : uint8_t
    {
        None = 0,
        /// The actor cannot be edited.
        No_Edit = 1 << 0,
    };

    /// Checks whether a flag is set in a mask.
    constexpr bool HasFlag(uint8_t mask, Flags flag)
    {
        return (mask & flag) != 0;
    }

    /// Adds a flag to a mask.
    constexpr void AddFlag(uint8_t& mask, Flags flag)
    {
        mask |= flag;
    }

    /// Removes a flag from a mask.
    constexpr void RemoveFlag(uint8_t& mask, Flags flag)
    {
        mask &= ~flag;
    }
}
