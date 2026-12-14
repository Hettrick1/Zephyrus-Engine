#pragma once

#include <limits>
#include <cmath>
#include <cstdlib>
#include <ctime>

namespace zpMaths
{
    const float PI = 3.1415926535f;
    const float TWO_PI = PI * 2.0f;
    const float PI_HALVED = PI / 2.0f;
    const float INFINITY_POS = std::numeric_limits<float>::infinity();
    const float INFINITY_NEG = -INFINITY_POS;

    /// Converts degrees to radians.
    inline float ToRad(float degrees) { return degrees * PI / 180.0f; }

    /// Converts radians to degrees.
    inline float ToDeg(float radians) { return radians * 180.0f / PI; }

    /// Checks whether a value is close to zero.
    inline bool NearZero(float val, float epsilon = 0.001f) { return fabs(val) <= epsilon; }

    /// Returns the greater of two values.
    template<typename T>
    T Max(const T& a, const T& b) { return a < b ? b : a; }

    /// Returns the smaller of two values.
    template<typename T>
    T Min(const T& a, const T& b) { return a < b ? a : b; }

    /// Clamps a value between a lower and an upper bound.
    template<typename T>
    T Clamp(const T& val, const T& lower, const T& upper) { return Min(upper, Max(val, lower)); }

    /// Returns the absolute value.
    inline float Abs(float val) { return fabs(val); }

    /// Returns the cosine of an angle in radians.
    inline float Cos(float angle) { return cosf(angle); }

    /// Returns the sine of an angle in radians.
    inline float Sin(float angle) { return sinf(angle); }

    /// Returns the tangent of an angle in radians.
    inline float Tan(float angle) { return tanf(angle); }

    /// Returns the arc cosine of a value, in radians.
    inline float ACos(float angle) { return acosf(angle); }

    /// Returns the angle of a point, in radians, from its opposite and adjacent sides.
    inline float ATan2(float opposite, float adjacent) { return atan2f(opposite, adjacent); }

    /// Returns the cotangent of an angle in radians.
    inline float Cot(float angle) { return 1.0f / Tan(angle); }

    /// Interpolates linearly between two values.
    inline float Lerp(float a, float b, float t) { return a + t * (b - a); }

    /// Returns the square root of a value.
    inline float Sqrt(float val) { return sqrtf(val); }

    /// Returns the floating-point remainder of a division.
    inline float Fmod(float numer, float denom) { return std::fmod(numer, denom); }

    /// Rounds a float to an integer.
    inline int Round(float val) { return static_cast<int>(val); }

    /// Seeds the random generator with the current time.
    inline void InitRandom()
    {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
    }

    /// Returns a random float between a minimum and a maximum, both included.
    inline float RandomRange(float min, float max)
    {
        static bool initialized = false;
        if (!initialized)
        {
            InitRandom();
            initialized = true;
        }

        float random = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
        return min + random * (max - min);
    }

    /// Returns a random integer between a minimum and a maximum, both included.
    inline int RandomRange(int min, int max)
    {
        static bool initialized = false;
        if (!initialized)
        {
            InitRandom();
            initialized = true;
        }

        return min + (std::rand() % (max - min + 1));
    }

    /// Rounds a float to a number of decimals.
    inline float roundFloat(float x, int precision)
    {
        float power_of_10 = static_cast<float>(std::pow(10, precision));
        return std::round(x * power_of_10) / power_of_10;
    }

    /// Checks whether two values are closer than an epsilon.
    inline bool NearlyEquals(float a, float b, float epsilon = 0.001f)
    {
        auto diff = a - b;
        return (diff < epsilon) && (-diff < epsilon);
    }
}
