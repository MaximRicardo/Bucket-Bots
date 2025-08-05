#include "math_plane.h"
#include "m_wall.h"
#include "math_funcs.h"
#include "math_line.h"
#include "p_player.h"
#include "vec2.h"
#include "vec3.h"
#include <math.h>

struct Math_Plane Math_Plane(struct Vec2 normal, float d)
{
    struct Math_Plane ret;
    ret.normal = normal;
    ret.d = d;
    return ret;
}

struct Math_Plane Math_wall_plane(const struct M_Wall *wall)
{
    struct Math_Line line = Math_Line(wall->start, wall->end);
    return Math_line_plane(&line);
}

struct Math_Plane Math_line_plane(const struct Math_Line *line)
{
    struct Vec2 diff = Vec2_sub(line->end, line->start);

    struct Vec2 normal = Vec2_normalize(Vec2(diff.y, -diff.x));
    float d = Vec2_dot(normal, line->start);

    return Math_Plane(normal, d);
}

struct Math_Plane Math_player_plane(const struct P_Player *player)
{
    struct Vec2 normal = P_forward_vec(player);
    float d = Vec2_dot(normal, Vec3_to_Vec2(player->pos));
    return Math_Plane(normal, d);
}

struct Vec2 Math_line_plane_intersection(const struct Math_Plane *self,
                                         struct Vec2 start, struct Vec2 end,
                                         float *t)
{
    float ad = Vec2_dot(start, self->normal);
    float bd = Vec2_dot(end, self->normal);
    *t = (self->d - ad) / (bd - ad);
    struct Vec2 line_start_to_end = Vec2_sub(end, start);
    struct Vec2 line_to_intersect = Vec2_mul(line_start_to_end, *t);
    return Vec2_add(start, line_to_intersect);
}

bool Math_line_intersects(const struct Math_Plane *self, struct Vec2 start,
                          struct Vec2 end)
{
    return Math_point_behind(self, start) != Math_point_behind(self, end);
}

bool Math_point_behind(const struct Math_Plane *self, struct Vec2 p)
{
    float p_d = Vec2_dot(self->normal, p);
    return p_d < self->d;
}

bool Math_point_infront(const struct Math_Plane *self, struct Vec2 p)
{
    float p_d = Vec2_dot(self->normal, p);
    return p_d > self->d;
}

bool Math_point_on(const struct Math_Plane *self, struct Vec2 p, float epsilon)
{
    float p_d = Vec2_dot(self->normal, p);
    return Math_approx_eq(p_d, self->d, epsilon);
}

static void match_wall_dir(struct M_Wall *wall, struct Vec2 intended_dir)
{
    if (Vec2_dot(Math_wall_plane(wall).normal, intended_dir) < 0.f) {
        struct Vec2 tmp = wall->start;
        wall->start = wall->end;
        wall->end = tmp;
    }
}

enum Math_SplitRet Math_split_wall(const struct M_Wall *self,
                                   const struct Math_Plane *plane,
                                   struct M_Wall *infront,
                                   struct M_Wall *behind)
{
    if (!Math_line_intersects(plane, self->start, self->end)) {
        bool center_infront = Math_point_infront(plane, M_wall_center(self));
        if (center_infront) {
            *infront = *self;
            return MATH_SPLIT_INFRONT;
        } else {
            *behind = *self;
            return MATH_SPLIT_BEHIND;
        }
    } else {
        float t;
        struct Vec2 p =
            Math_line_plane_intersection(plane, self->start, self->end, &t);
        float dist = Vec2_dist(p, self->start);

        bool start_behind = Math_point_behind(plane, self->start);
        struct Vec2 behind_p = start_behind ? self->start : self->end;
        struct Vec2 infront_p = start_behind ? self->end : self->start;

        *infront = M_Wall(infront_p, p, self->tex, self->tex_offset,
                          self->tex_scale, self->is_portal, self->parent);
        *behind = M_Wall(p, behind_p, self->tex,
                         Vec2_add(self->tex_offset, Vec2(dist, 0.f)),
                         self->tex_scale, self->is_portal, self->parent);

        struct Vec2 self_n = Math_wall_plane(self).normal;
        match_wall_dir(infront, self_n);
        match_wall_dir(behind, self_n);

        return MATH_SPLIT_BOTH;
    }
}

bool Math_planes_coincident(const struct Math_Plane *a,
                            const struct Math_Plane *b, float epsilon)
{
    struct Math_Plane flipped_b = Math_flip_plane(b);

    return (Vec2_dot(a->normal, b->normal) > 1.f - epsilon &&
            Math_approx_eq(a->d, b->d, epsilon)) ||
           (Vec2_dot(a->normal, flipped_b.normal) > 1.f - epsilon &&
            Math_approx_eq(a->d, flipped_b.d, epsilon));
}

struct Math_Plane Math_flip_plane(const struct Math_Plane *self)
{
    return Math_Plane(Vec2_mul(self->normal, -1.f), -self->d);
}

float Math_perp_dist(const struct Math_Plane *self, struct Vec2 p)
{
    return fabsf(Math_signed_perp_dist(self, p));
}

float Math_signed_perp_dist(const struct Math_Plane *self, struct Vec2 p)
{
    float p_d = Vec2_dot(self->normal, p);
    return p_d - self->d;
}
