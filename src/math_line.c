#include "math_line.h"
#include "isize.h"
#include "macros.h"
#include "math_aabb.h"
#include "math_funcs.h"
#include "math_plane.h"
#include <math.h>

#define COLINEAR_EPSILON 0.01f

struct Math_Line Math_Line(struct Vec2 start, struct Vec2 end)
{
    struct Math_Line ret;
    ret.start = start;
    ret.end = end;
    return ret;
}

static bool on_line(const struct Math_Line *line, struct Vec2 p)
{
    return p.x <= fmaxf(line->start.x, line->end.x) &&
           p.x >= fminf(line->start.x, line->end.x) &&
           p.y <= fmaxf(line->start.y, line->end.y) &&
           p.y >= fminf(line->start.y, line->end.y);
}

enum Orientation {

    COLINEAR,
    CLOCKWISE,
    CNTR_CLOCKWISE,
};

enum Orientation orientation(struct Vec2 p, struct Vec2 q, struct Vec2 r)
{
    float val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);

    if (Math_approx_eq(val, 0.f, COLINEAR_EPSILON))
        return COLINEAR;

    return val > 0.f ? CLOCKWISE : CNTR_CLOCKWISE;
}

static bool do_lines_intersect(const struct Math_Line *a,
                               const struct Math_Line *b)
{
    enum Orientation o1 = orientation(a->start, a->end, b->start);
    enum Orientation o2 = orientation(a->start, a->end, b->end);
    enum Orientation o3 = orientation(b->start, b->end, a->start);
    enum Orientation o4 = orientation(b->start, b->end, a->end);

    if (o1 != o2 && o3 != o4)
        return true;

    if (o1 == COLINEAR && on_line(a, b->start))
        return true;
    else if (o2 == COLINEAR && on_line(a, b->end))
        return true;
    else if (o3 == COLINEAR && on_line(b, a->start))
        return true;
    else if (o4 == COLINEAR && on_line(b, a->end))
        return true;
    return false;
}

bool Math_lines_intersection(const struct Math_Line *a,
                             const struct Math_Line *b, struct Vec2 *hit_p)
{
    if (!do_lines_intersect(a, b))
        return false;

    struct Math_Plane a_p = Math_line_plane(a);
    float t;
    *hit_p = Math_line_plane_intersection(&a_p, b->start, b->end, &t);
    return true;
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
