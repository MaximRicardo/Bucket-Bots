#include "vec2.h"
#include "math_funcs.h"
#include "vec2i.h"
#include "vec3.h"
#include <math.h>

struct Vec2 Vec2(float x, float y)
{
    struct Vec2 ret;
    ret.x = x;
    ret.y = y;
    return ret;
}

struct Vec2 Vec2_add(struct Vec2 a, struct Vec2 b)
{
    return Vec2(a.x + b.x, a.y + b.y);
}

struct Vec2 Vec2_sub(struct Vec2 a, struct Vec2 b)
{
    return Vec2(a.x - b.x, a.y - b.y);
}

struct Vec2 Vec2_mul_v(struct Vec2 a, struct Vec2 b)
{
    return Vec2(a.x * b.x, a.y * b.y);
}

struct Vec2 Vec2_div_v(struct Vec2 a, struct Vec2 b)
{
    return Vec2(a.x / b.x, a.y / b.y);
}

struct Vec2 Vec2_mul(struct Vec2 a, float b)
{
    return Vec2(a.x * b, a.y * b);
}

struct Vec2 Vec2_div(struct Vec2 a, float b)
{
    return Vec2(a.x / b, a.y / b);
}

float Vec2_dot(struct Vec2 a, struct Vec2 b)
{
    return a.x * b.x + a.y * b.y;
}

float Vec2_length(struct Vec2 a)
{
    return sqrtf(Vec2_dot(a, a));
}

struct Vec2 Vec2_normalize(struct Vec2 a)
{
    return Vec2_div(a, Vec2_length(a));
}

struct Vec2 Vec2_mix(struct Vec2 a, struct Vec2 b, float t)
{
    return Vec2_add(a, Vec2_mul(Vec2_sub(b, a), t));
}

float Vec2_dist(struct Vec2 a, struct Vec2 b)
{
    float diff_x = b.x - a.x;
    float diff_y = b.y - a.y;
    return sqrtf(diff_x * diff_x + diff_y * diff_y);
}

struct Vec2 Vec2_rotate(struct Vec2 a, float radians)
{
    return Vec2(a.x * cosf(radians) - a.y * sinf(radians),
                a.x * sinf(radians) + a.y * cosf(radians));
}

float Vec2_norm_dist(struct Vec2 start, struct Vec2 end, struct Vec2 v)
{
    return Math_norm_dist(0.f, Vec2_dist(end, start), Vec2_dist(v, start));
}

struct Vec2i Vec2_to_Vec2i(struct Vec2 v)
{
    return Vec2i(v.x, v.y);
}

struct Vec3 Vec2_to_Vec3(struct Vec2 v)
{
    return Vec3(v.x, v.y, 0.f);
}
