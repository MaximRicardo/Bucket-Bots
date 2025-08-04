#include "p_player.h"
#include "math_fov.h"
#include "p_input.h"
#include "vec2.h"
#include "vec3.h"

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

void P_handle_input(struct P_Player *self, float delta_time)
{
    float mov_dist = self->move_speed * delta_time;
    float rot_dist = self->turn_speed * delta_time;

    struct Vec3 forward = Vec2_to_Vec3(Vec2_mul(P_forward_vec(self), mov_dist));
    struct Vec3 right = Vec2_to_Vec3(Vec2_mul(P_right_vec(self), mov_dist));

    if (P_key_down(P_KEY_W))
        self->pos = Vec3_add(self->pos, forward);
    if (P_key_down(P_KEY_S))
        self->pos = Vec3_sub(self->pos, forward);
    if (P_key_down(P_KEY_A))
        self->pos = Vec3_sub(self->pos, right);
    if (P_key_down(P_KEY_D))
        self->pos = Vec3_add(self->pos, right);

    if (P_key_down(P_KEY_LEFT))
        self->yaw -= rot_dist;
    if (P_key_down(P_KEY_RIGHT))
        self->yaw += rot_dist;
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
