#pragma once

struct Vec2i;
struct Vec2;

struct Vec3 {

    float x, y, z;
};

struct Vec3 Vec3(float x, float y, float z);

struct Vec3 Vec3_add(struct Vec3 a, struct Vec3 b);
struct Vec3 Vec3_sub(struct Vec3 a, struct Vec3 b);
struct Vec3 Vec3_mul_v(struct Vec3 a, struct Vec3 b); // component-wise
struct Vec3 Vec3_div_v(struct Vec3 a, struct Vec3 b); // component-wise
struct Vec3 Vec3_mul(struct Vec3 a, float b);
struct Vec3 Vec3_div(struct Vec3 a, float b);
float Vec3_dot(struct Vec3 a, struct Vec3 b);
struct Vec3 Vec3_cross(struct Vec3 a, struct Vec3 b);
float Vec3_length(struct Vec3 a);
struct Vec3 Vec3_normalize(struct Vec3 a);
struct Vec3 Vec3_mix(struct Vec3 a, struct Vec3 b, float t);
float Vec3_dist(struct Vec3 a, struct Vec3 b);
struct Vec3 Vec3_rot_z(struct Vec3 a, float radians);

struct Vec2 Vec3_to_Vec2(struct Vec3 v);
struct Vec2i Vec3_to_Vec2i(struct Vec3 v);
