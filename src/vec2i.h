#pragma once

#include <stdint.h>

struct Vec2;
struct Vec3;

struct Vec2i {

    int32_t x, y;
};

struct Vec2i Vec2i(int32_t x, int32_t y);

struct Vec2i Vec2i_add(struct Vec2i a, struct Vec2i b);
struct Vec2i Vec2i_sub(struct Vec2i a, struct Vec2i b);
struct Vec2i Vec2i_mul_v(struct Vec2i a, struct Vec2i b);
struct Vec2i Vec2i_div_v(struct Vec2i a, struct Vec2i b);
struct Vec2i Vec2i_mul(struct Vec2i a, int32_t b);
struct Vec2i Vec2i_div(struct Vec2i a, int32_t b);
int32_t Vec2i_dot(struct Vec2i a, struct Vec2i b);
float Vec2i_length(struct Vec2i a);
float Vec2i_dist(struct Vec2i a, struct Vec2i b);

struct Vec2 Vec2i_to_Vec2(struct Vec2i v);
struct Vec3 Vec2i_to_Vec3(struct Vec2i v);
