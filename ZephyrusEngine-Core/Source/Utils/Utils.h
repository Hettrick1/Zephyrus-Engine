#pragma once

#include <string_view>
#include <string>
#include <cmath>
#include <cstdint>

/// The version of the engine.
inline constexpr std::string_view ENGINE_VERSION = "1.0.0";

/// Converts a file size to a readable string, with units of 1024 (B, KiB, MiB, GiB).
inline std::string StringifyFileSize(uint64_t size)
{
    static constexpr std::string_view FILE_SIZE_UNITS[]
    {
        "B", "KiB", "MiB", "GiB"
    };
    int counter = 0;
    double mantissa;
    for (mantissa = static_cast<double>(size); mantissa >= 1024.0; ++counter)
    {
        mantissa /= 1024.0;
    }

    std::string result = std::to_string(static_cast<int>(std::ceil(mantissa)));
    result.reserve(result.size() + 5);
    result.push_back(' ');
    if (counter < 4)
    {
        result += FILE_SIZE_UNITS[counter];
    }

    return result;
}