#include "math_funcs.h"
#include "math_def.h"
#include <math.h>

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
