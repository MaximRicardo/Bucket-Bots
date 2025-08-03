#include "vec3.h"
#include "vec2.h"
#include "vec2i.h"
#include <math.h>

struct Vec3 Vec3_add(struct Vec3 a, struct Vec3 b)
{
    return (struct Vec3){.x = a.x + b.x, .y = a.y + b.y, .z = a.z + b.z};
}

struct Vec3 Vec3_sub(struct Vec3 a, struct Vec3 b)
{
    return (struct Vec3){.x = a.x - b.x, .y = a.y - b.y, .z = a.z - b.z};
}

struct Vec3 Vec3_mul_v(struct Vec3 a, struct Vec3 b)
{
    return (struct Vec3){.x = a.x * b.x, .y = a.y * b.y, .z = a.z * b.z};
}

struct Vec3 Vec3_div_v(struct Vec3 a, struct Vec3 b)
{
    return (struct Vec3){.x = a.x / b.x, .y = a.y / b.y, .z = a.z / b.z};
}

struct Vec3 Vec3_mul(struct Vec3 a, float b)
{
    return (struct Vec3){.x = a.x * b, .y = a.y * b, .z = a.z * b};
}

struct Vec3 Vec3_div(struct Vec3 a, float b)
{
    return (struct Vec3){.x = a.x / b, .y = a.y / b, .z = a.z / b};
}

float Vec3_dot(struct Vec3 a, struct Vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

struct Vec3 Vec3_cross(struct Vec3 a, struct Vec3 b)
{
    return (struct Vec3){.x = a.y * b.z - a.z * b.y,
                         .y = a.z * b.x - a.x * b.z,
                         .z = a.x * b.y - a.y * b.x};
}

float Vec3_length(const struct Vec3 a)
{
    return sqrtf(Vec3_dot(a, a));
}

struct Vec3 Vec3_normalize(const struct Vec3 a)
{
    return Vec3_div(a, Vec3_length(a));
}

struct Vec3 Vec3_mix(struct Vec3 a, struct Vec3 b, float t)
{
    return Vec3_add(a, Vec3_mul(Vec3_sub(b, a), t));
}

float Vec3_dist(struct Vec3 a, struct Vec3 b)
{
    float diff_x = b.x - a.x;
    float diff_y = b.y - a.y;
    float diff_z = b.z - a.z;
    return sqrtf(diff_x * diff_x + diff_y * diff_y + diff_z * diff_z);
}

struct Vec2 Vec3_to_Vec2(struct Vec3 v)
{
    return (struct Vec2){.x = v.x, .y = v.y};
}

struct Vec2i Vec3_to_Vec2i(struct Vec3 v)
{
    return (struct Vec2i){.x = v.x, .y = v.y};
}
