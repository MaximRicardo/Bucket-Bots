#pragma once

struct Vec3;
struct Vec2i;

struct Vec2 {

    float x, y;
};

struct Vec2 Vec2(float x, float y);

struct Vec2 Vec2_add(struct Vec2 a, struct Vec2 b);
struct Vec2 Vec2_sub(struct Vec2 a, struct Vec2 b);
struct Vec2 Vec2_mul_v(struct Vec2 a, struct Vec2 b); // component-wise
struct Vec2 Vec2_div_v(struct Vec2 a, struct Vec2 b); // component-wise
struct Vec2 Vec2_mul(struct Vec2 a, float b);
struct Vec2 Vec2_div(struct Vec2 a, float b);
float Vec2_dot(struct Vec2 a, struct Vec2 b);
float Vec2_length(struct Vec2 a);
struct Vec2 Vec2_normalize(struct Vec2 a);
struct Vec2 Vec2_mix(struct Vec2 a, struct Vec2 b, float t);
float Vec2_dist(struct Vec2 a, struct Vec2 b);
struct Vec2 Vec2_rotate(struct Vec2 a, float radians); // clockwise
float Vec2_norm_dist(struct Vec2 start, struct Vec2 end, struct Vec2 v);

struct Vec2i Vec2_to_Vec2i(struct Vec2 v);
struct Vec3 Vec2_to_Vec3(struct Vec2 v);
