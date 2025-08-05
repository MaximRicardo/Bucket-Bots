#include "math_aabb.h"

struct Math_AABB2D Math_AABB2D(struct Vec2 min, struct Vec2 max)
{
    struct Math_AABB2D ret;
    ret.min = min;
    ret.max = max;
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

struct Math_AABB3D Math_AABB3D(struct Vec3 min, struct Vec3 max)
{
    struct Math_AABB3D ret;
    ret.min = min;
    ret.max = max;
    return ret;
}
