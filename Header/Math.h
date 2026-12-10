#pragma once

#include <type_traits>

#include "Primitives.h"

#define PI_F 3.14159265f
#define QUARTER_PI_F PI_F * 0.25f
#define HALF_PI_F PI_F * 0.5f
#define TWO_PI_F PI_F * 2.f

#define PI 3.1415926535897932
#define QUARTER_PI PI * 0.25
#define HALF_PI PI * 0.5
#define TWO_PI PI * 2.0

template<typename T>
inline T DegToRad(T IN_Deg) noexcept(true) { return (IN_Deg * HALF_PI) / 90.0; }

template<typename T>
inline T RadToDeg(T IN_Rad) noexcept(true) { return (IN_Rad * 90.0) / HALF_PI; }

template<typename T>
inline T SquarePow(T IN_Base) noexcept(true) { return IN_Base * IN_Base; }

template<typename T>
inline T CubicPow(T IN_Base) noexcept(true) { return IN_Base * IN_Base * IN_Base; }

template<typename T, typename C>
C Pow(C IN_Base, T IN_Exponent) noexcept(true)
{
    T Index = 0;
    C Result = 1;

    while(Index < IN_Exponent)
    {
        Result = Result * IN_Base;

        ++Index;
    }

    return Result;
}

template<typename T>
T SquarePowShift(T IN_Offset)  noexcept(true)
{
    T iBase = 1;

    if(IN_Offset > sizeof(T) * 8 - 1)
        return iBase << sizeof(T) * 8 - 1;

    return iBase << IN_Offset;
}
