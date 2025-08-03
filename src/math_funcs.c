#include "math_funcs.h"

float Math_mix(float a, float b, float t)
{
    return a + (b - a) * t;
}
