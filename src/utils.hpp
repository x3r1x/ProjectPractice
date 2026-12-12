//
// Created by x3r1x on 11/10/26.
//
#pragma once

#include <cmath>
#include <random>

namespace UtilsContext
{
constexpr float PI = 3.1415926535;
constexpr float TWO_PI = 2 * PI;
} // namespace

static int GenerateRandomNumber(const int start, const int finish)
{
    const int actualFinish = finish - 1;

    static std::random_device randomDevice;
    static std::mt19937 gen(randomDevice());
    std::uniform_int_distribution<> distribution(start, actualFinish);

    return distribution(gen);
}

inline float NormalizeAngleDiff(const float a, const float b)
{
    float diff = std::fmod(a - b + UtilsContext::PI, UtilsContext::TWO_PI);

    if (diff < 0.0f)
    {
        diff += UtilsContext::TWO_PI;
    }

    return diff - UtilsContext::PI;
}