#pragma once

#include "vec2.h"
#include "vec3.h"

struct Math_Ray2D {

    struct Vec2 origin;
    struct Vec2 dir;
};

struct Math_Ray2D Math_Ray2D(struct Vec2 origin, struct Vec2 dir);

struct Math_Ray3D {

    struct Vec3 origin;
    struct Vec3 dir;
};

struct Math_Ray3D Math_Ray3D(struct Vec3 origin, struct Vec3 dir);
struct Math_Ray2D Math_ray3d_to_2d(const struct Math_Ray3D *self);
