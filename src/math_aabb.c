#include "math_aabb.h"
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

void Math_aabb2d_lines(struct Math_AABB2D *self, struct Math_Line lines[4])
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
