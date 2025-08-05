#pragma once

#include "math_line.h"
#include "vec2.h"
#include "vec3.h"

struct Math_AABB2D {

    struct Vec2 min;
    struct Vec2 max;
};

struct Math_AABB2D Math_AABB2D(struct Vec2 min, struct Vec2 max);
void Math_aabb2d_lines(struct Math_AABB2D *self, struct Math_Line lines[4]);

struct Math_AABB3D {

    struct Vec3 min;
    struct Vec3 max;
};

struct Math_AABB3D Math_AABB3D(struct Vec3 min, struct Vec3 max);
