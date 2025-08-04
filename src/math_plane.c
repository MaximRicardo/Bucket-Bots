#include "math_plane.h"
#include "m_wall.h"
#include "math_funcs.h"
#include "vec2.h"
#include "vec3.h"
#include <math.h>

static void swap_walls(struct M_Wall *a, struct M_Wall *b)
{
    struct M_Wall tmp = *a;
    *a = *b;
    *b = tmp;
}

struct Math_Plane Math_Plane(struct Vec2 normal, float d)
{
    struct Math_Plane ret;
    ret.normal = normal;
    ret.d = d;
    return ret;
}

struct Math_Plane Math_wall_plane(const struct M_Wall *wall)
{
    struct Vec2 diff = Vec2_sub(wall->end, wall->start);

    struct Vec2 normal = Vec2_normalize(Vec2(diff.y, -diff.x));
    float d = Vec2_dot(normal, wall->start);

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

enum Math_SplitRet Math_split_wall(const struct M_Wall *self,
                                   const struct Math_Plane *plane,
                                   struct M_Wall *infront,
                                   struct M_Wall *behind)
{
    bool start_infront = Math_point_infront(plane, self->start);

    if (!Math_line_intersects(plane, self->start, self->end)) {
        if (start_infront) {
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

        *infront = M_Wall(self->start, p, self->tex, self->tex_offset,
                          self->tex_scale, self->is_portal, self->parent);
        *behind = M_Wall(p, self->end, self->tex,
                         Vec2_add(self->tex_offset, Vec2(dist, 0.f)),
                         self->tex_scale, self->is_portal, self->parent);

        if (!start_infront)
            swap_walls(infront, behind);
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
    float p_d = Vec2_dot(self->normal, p);
    return fabsf(p_d - self->d);
}
