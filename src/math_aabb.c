#include "math_aabb.h"
#include "isize.h"
#include "macros.h"
#include "math_line.h"
#include "math_plane.h"
#include "vec2.h"

struct Math_AABB2D Math_AABB2D(struct Vec2 min, struct Vec2 max)
{
    struct Math_AABB2D ret;
    ret.min = min;
    ret.max = max;
    return ret;
}

struct Math_AABB2D Math_AABB2D_from_center(struct Vec2 center, struct Vec2 size)
{
    struct Vec2 h_size = Vec2_div(size, 2.f);

    struct Math_AABB2D ret;
    ret.min = Vec2_sub(center, h_size);
    ret.max = Vec2_add(center, h_size);
    return ret;
}

void Math_aabb2d_lines(const struct Math_AABB2D *self,
                       struct Math_Line lines[4])
{
    lines[0] = Math_Line(Vec2(self->min.x, self->min.y),
                         Vec2(self->max.x, self->min.y));
    lines[1] = Math_Line(Vec2(self->max.x, self->min.y),
                         Vec2(self->max.x, self->max.y));
    lines[2] = Math_Line(Vec2(self->max.x, self->max.y),
                         Vec2(self->min.x, self->max.y));
    lines[3] = Math_Line(Vec2(self->min.x, self->max.y),
                         Vec2(self->min.x, self->min.y));
}

void Math_aabb2d_vertices(const struct Math_AABB2D *self, struct Vec2 vs[4])
{
    vs[0] = Vec2(self->min.x, self->min.y);
    vs[1] = Vec2(self->max.x, self->min.y);
    vs[2] = Vec2(self->min.x, self->max.y);
    vs[3] = Vec2(self->max.x, self->max.y);
}

struct Vec2 Math_aabb2d_center(const struct Math_AABB2D *self)
{
    return Vec2_mix(self->min, self->max, 0.5f);
}

bool Math_aabb2d_collision(const struct Math_AABB2D *self,
                           struct Vec2 self_movedist,
                           const struct Math_AABB2D *other,
                           struct Vec2 *hit_center,
                           struct Math_Plane *hit_plane)
{
    // uses the minkowksi sum (difference? idk)

    struct Vec2 self_size = Vec2_sub(self->max, self->min);
    struct Vec2 other_size = Vec2_sub(other->max, other->min);
    struct Vec2 total_size = Vec2_add(self_size, other_size);

    struct Vec2 self_c = Math_aabb2d_center(self);
    struct Vec2 other_c = Math_aabb2d_center(other);

    struct Math_AABB2D total = Math_AABB2D_from_center(other_c, total_size);

    struct Math_Line box_lines[4];
    Math_aabb2d_lines(&total, box_lines);

    struct Math_Line move = Math_Line(self_c, Vec2_add(self_c, self_movedist));
    struct Vec2 closest_p = move.end;
    struct Math_Plane closest_plane;
    bool hit = false;
    for (isize_t i = 0; i < S_ARR_LEN(box_lines); ++i) {
        struct Vec2 hit_p;
        if (!Math_lines_intersection(&move, &box_lines[i], &hit_p))
            continue;

        float dist = Vec2_dist(hit_p, move.start);
        if (dist < Vec2_dist(closest_p, move.start)) {
            hit = true;
            closest_p = hit_p;
            closest_plane = Math_line_plane(&box_lines[i]);
        }
    }

    if (hit) {
        *hit_center = closest_p;
        *hit_plane = closest_plane;
    }
    return hit;
}

struct Vec2 Math_aabb2d_dims(const struct Math_AABB2D *self)
{
    return Vec2_sub(self->max, self->min);
}

struct Math_AABB3D Math_AABB3D(struct Vec3 min, struct Vec3 max)
{
    struct Math_AABB3D ret;
    ret.min = min;
    ret.max = max;
    return ret;
}

void Math_aabb3d_vertices(const struct Math_AABB3D *self, struct Vec3 vs[8])
{
    vs[0] = Vec3(self->min.x, self->min.y, self->min.z);
    vs[1] = Vec3(self->max.x, self->min.y, self->min.z);
    vs[2] = Vec3(self->min.x, self->max.y, self->min.z);
    vs[3] = Vec3(self->max.x, self->max.y, self->min.z);
    vs[4] = Vec3(self->min.x, self->min.y, self->max.z);
    vs[5] = Vec3(self->max.x, self->min.y, self->max.z);
    vs[6] = Vec3(self->min.x, self->max.y, self->max.z);
    vs[7] = Vec3(self->max.x, self->max.y, self->max.z);
}

struct Vec3 Math_aabb3d_center(const struct Math_AABB3D *self)
{
    return Vec3_mix(self->min, self->max, 0.5f);
}
