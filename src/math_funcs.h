#pragma once

#include <stdint.h>

#define MATH_MIN(x, y) ((x) < (y) ? (x) : (y))
#define MATH_MAX(x, y) ((x) > (y) ? (x) : (y))
#define MATH_SIGN(x) ((x) < 0 ? -1 : (x) > 0 ? 1 : 0)
#define MATH_ABS(x) ((x) < 0 ? -(x) : (x))
#define MATH_CLAMP(x, min, max) (MATH_MIN((max), MATH_MAX((min), (x))))

float Math_mix(float a, float b, float t);
float Math_rad_2_deg(float radians);
float Math_deg_2_rad(float degrees);
float Math_approx_eq(float x, float y, float epsilon);
float Math_norm_dist(float start, float end, float x);
float Math_norm_dist_i32(int32_t start, int32_t end, int32_t x);
