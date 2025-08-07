#include "math_funcs.h"
#include "math_vals.h"
#include <math.h>
#include <stdint.h>

float Math_mix(float a, float b, float t)
{
    return a + (b - a) * t;
}

float Math_rad_2_deg(float radians)
{
    return radians * (180.f / MATH_PI);
}

float Math_deg_2_rad(float degrees)
{
    return degrees * (MATH_PI / 180.f);
}

float Math_approx_eq(float x, float y, float epsilon)
{
    return fabsf(x - y) < epsilon;
}

float Math_norm_dist(float start, float end, float x)
{
    float min = MATH_MIN(start, end);
    float max = MATH_MAX(start, end);
    float t = (x - min) / (max - min);
    if (start > end)
        t = 1.f - t;
    return t;
}

float Math_norm_dist_i32(int32_t start, int32_t end, int32_t x)
{
    int32_t min = MATH_MIN(start, end);
    int32_t max = MATH_MAX(start, end);
    float t = (float)(x - min) / (max - min);
    if (start > end)
        t = 1.f - t;
    return t;
}
