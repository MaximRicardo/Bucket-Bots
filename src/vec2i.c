#include "vec2i.h"
#include "vec2.h"
#include "vec3.h"
#include <math.h>
#include <stdint.h>

struct Vec2i Vec2i(int32_t x, int32_t y)
{
    struct Vec2i ret;
    ret.x = x;
    ret.y = y;
    return ret;
}

struct Vec2i Vec2i_add(struct Vec2i a, struct Vec2i b)
{
    return Vec2i(a.x + b.x, a.y + b.y);
}

struct Vec2i Vec2i_sub(struct Vec2i a, struct Vec2i b)
{
    return Vec2i(a.x - b.x, a.y - b.y);
}

struct Vec2i Vec2i_mul_v(struct Vec2i a, struct Vec2i b)
{
    return Vec2i(a.x * b.x, a.y * b.y);
}

struct Vec2i Vec2i_div_v(struct Vec2i a, struct Vec2i b)
{
    return Vec2i(a.x / b.x, a.y / b.y);
}

struct Vec2i Vec2i_mul(struct Vec2i a, int32_t b)
{
    return Vec2i(a.x * b, a.y * b);
}

struct Vec2i Vec2i_div(struct Vec2i a, int32_t b)
{
    return Vec2i(a.x * b, a.y * b);
}

int32_t Vec2i_dot(struct Vec2i a, struct Vec2i b)
{
    return a.x * b.x + a.y * b.y;
}

float Vec2i_length(struct Vec2i a)
{
    return sqrtf(Vec2i_dot(a, a));
}

float Vec2i_dist(struct Vec2i a, struct Vec2i b)
{
    int32_t diff_x = b.x - a.x;
    int32_t diff_y = b.y - a.y;
    return sqrtf(diff_x * diff_x + diff_y * diff_y);
}

struct Vec2 Vec2i_to_Vec2(struct Vec2i v)
{
    return Vec2(v.x, v.y);
}

struct Vec3 Vec2i_to_Vec3(struct Vec2i v)
{
    return Vec3(v.x, v.y, 0.f);
}
