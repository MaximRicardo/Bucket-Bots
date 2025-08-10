#pragma once

#include "math_line.h"
#include "math_plane.h"
#include "vec2.h"
#include "vec3.h"
#include <stdbool.h>

struct Math_AABB2D {

    struct Vec2 min;
    struct Vec2 max;
};

struct Math_AABB2D Math_AABB2D(struct Vec2 min, struct Vec2 max);
struct Math_AABB2D Math_AABB2D_from_center(struct Vec2 center,
                                           struct Vec2 size);

void Math_aabb2d_lines(const struct Math_AABB2D *self,
                       struct Math_Line lines[4]);
void Math_aabb2d_vertices(const struct Math_AABB2D *self, struct Vec2 vs[4]);
struct Vec2 Math_aabb2d_center(const struct Math_AABB2D *self);
// hit_plane is set to the plane of the line of other that self collided with
bool Math_aabb2d_collision(const struct Math_AABB2D *self,
                           struct Vec2 self_movedist,
                           const struct Math_AABB2D *other,
                           struct Vec2 *hit_center,
                           struct Math_Plane *hit_plane);
struct Vec2 Math_aabb2d_dims(const struct Math_AABB2D *self);

struct Math_AABB3D {

    struct Vec3 min;
    struct Vec3 max;
};

struct Math_AABB3D Math_AABB3D(struct Vec3 min, struct Vec3 max);
void Math_aabb3d_vertices(const struct Math_AABB3D *self, struct Vec3 vs[8]);
struct Vec3 Math_aabb3d_center(const struct Math_AABB3D *self);
