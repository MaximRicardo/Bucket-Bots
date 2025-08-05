#include "p_player.h"
#include "isize.h"
#include "m_mover.h"
#include "math_fov.h"
#include "math_line.h"
#include "math_plane.h"
#include "p_input.h"
#include "p_vals.h"
#include "r_bsp.h"
#include "vec2.h"
#include "vec3.h"

#define INTERACT_DIST 1.f
#define N_COLLISION_PASSES 3
#define COLL_MOV_BACK_DIST 0.01f

struct P_Player P_Player(struct Vec3 pos, float yaw, float hfov,
                         float move_speed, float turn_speed)
{
    struct P_Player ret;
    ret.pos = pos;
    ret.yaw = yaw;
    ret.hfov = hfov;
    ret.vfov = Math_hfov_to_v(hfov);
    ret.move_speed = move_speed;
    ret.turn_speed = turn_speed;
    return ret;
}

static struct Vec3 apply_colision(struct Vec3 old_pos, struct Vec3 new_pos,
                                  const struct R_BSP *bsp)
{
    struct Vec3 ret;

    struct Math_Line mov_line =
        Math_Line(Vec3_to_Vec2(old_pos), Vec3_to_Vec2(new_pos));

    struct Vec2 hit_p;
    struct M_Wall hit_wall;
    if (R_line_intersection(&mov_line, old_pos.z, bsp, true, &hit_p, &hit_wall,
                            P_HITBOX_SIZE)) {
        struct Math_Plane plane = Math_wall_plane(&hit_wall);
        hit_p = Vec2_add(hit_p, Vec2_mul(plane.normal, COLL_MOV_BACK_DIST));
        ret = Vec3(hit_p.x, hit_p.y, new_pos.z);
    } else {
        ret = new_pos;
    }

    return ret;
}

void P_handle_input(struct P_Player *self, float delta_time,
                    const struct R_BSP *bsp, struct M_MoverVec *movers)
{
    float mov_dist = self->move_speed * delta_time;
    float rot_dist = self->turn_speed * delta_time;

    struct Vec3 forward = Vec2_to_Vec3(Vec2_mul(P_forward_vec(self), mov_dist));
    struct Vec3 right = Vec2_to_Vec3(Vec2_mul(P_right_vec(self), mov_dist));

    struct Vec3 old_pos = self->pos;

    if (P_key_down(P_KEY_W))
        self->pos = Vec3_add(self->pos, forward);
    if (P_key_down(P_KEY_S))
        self->pos = Vec3_sub(self->pos, forward);
    if (P_key_down(P_KEY_A))
        self->pos = Vec3_sub(self->pos, right);
    if (P_key_down(P_KEY_D))
        self->pos = Vec3_add(self->pos, right);

    for (isize_t i = 0; i < N_COLLISION_PASSES; ++i)
        self->pos = apply_colision(old_pos, self->pos, bsp);

    if (P_key_down(P_KEY_LEFT))
        self->yaw -= rot_dist;
    if (P_key_down(P_KEY_RIGHT))
        self->yaw += rot_dist;

    if (P_key_pressed(P_KEY_E))
        P_interact(self, bsp, movers);
}

struct Vec2 P_forward_vec(const struct P_Player *self)
{
    struct Vec2 v = Vec2(0.f, 1.f);
    return Vec2_rotate(v, -self->yaw);
}

struct Vec2 P_right_vec(const struct P_Player *self)
{
    struct Vec2 v = Vec2(1.f, 0.f);
    return Vec2_rotate(v, -self->yaw);
}

void P_interact(struct P_Player *self, const struct R_BSP *bsp,
                struct M_MoverVec *movers)
{
    struct Vec2 pos_2d = Vec3_to_Vec2(self->pos);
    struct Vec2 p =
        Vec2_add(pos_2d, Vec2_mul(P_forward_vec(self), INTERACT_DIST));
    struct Math_Line line = Math_Line(pos_2d, p);

    struct Vec2 hit_p;
    struct M_Wall hit_wall;
    if (!R_line_intersection(&line, self->pos.z, bsp, true, &hit_p, &hit_wall,
                             Vec3(0.01f, 0.01f, 0.01f)))
        hit_p = p;

    struct M_Sector *sect = R_get_point_sector(bsp, p);
    if (!sect)
        return;

    sect->activated = !sect->activated;
    struct M_Mover new = M_Mover(sect);
    M_add_mover(movers, &new);
}
