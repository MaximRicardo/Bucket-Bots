#include "math_line.h"
#include "isize.h"
#include "macros.h"
#include "math_aabb.h"
#include "math_plane.h"
#include "vec2.h"

#define COLINEAR_EPSILON 0.01f

struct Math_Line Math_Line(struct Vec2 start, struct Vec2 end)
{
    struct Math_Line ret;
    ret.start = start;
    ret.end = end;
    return ret;
}

bool Math_lines_intersection(const struct Math_Line *a,
                             const struct Math_Line *b, struct Vec2 *hit_p)
{
    struct Math_Plane a_p = Math_line_plane(a);
    if (Math_point_behind(&a_p, b->start) == Math_point_behind(&a_p, b->end))
        return false;

    float t;
    *hit_p = Math_line_plane_intersection(&a_p, b->start, b->end, &t);

    float a_len = Vec2_dist(a->start, a->end);
    bool outside = Vec2_dist(*hit_p, a->start) > a_len ||
                   Vec2_dist(*hit_p, a->end) > a_len;
    return !outside;
}

bool Math_line_aabb2d_intersection(const struct Math_Line *line,
                                   const struct Math_AABB2D *box,
                                   struct Vec2 *hit_p)
{
    struct Math_Line b_lines[4];
    Math_aabb2d_lines(box, b_lines);

    for (isize_t i = 0; i < S_ARR_LEN(b_lines); ++i) {
        if (Math_lines_intersection(line, &b_lines[i], hit_p))
            return true;
    }

    return false;
}
