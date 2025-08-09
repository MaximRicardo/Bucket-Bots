#pragma once

#include "vec2.h"
#include "vec2i.h"
#include <stdbool.h>

struct Math_AABB2D;

struct Math_Line {

    struct Vec2 start;
    struct Vec2 end;
};

struct Math_Line Math_Line(struct Vec2 start, struct Vec2 end);
bool Math_lines_intersection(const struct Math_Line *a,
                             const struct Math_Line *b, struct Vec2 *hit_p);
bool Math_line_aabb2d_intersection(const struct Math_Line *line,
                                   const struct Math_AABB2D *box,
                                   struct Vec2 *hit_p);
