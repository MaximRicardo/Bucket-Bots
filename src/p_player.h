#pragma once

#include "m_mover.h"
#include "r_bsp.h"
#include "vec3.h"

struct P_Player {

    struct Vec3 pos;
    float yaw;

    float hfov;
    float vfov;

    float move_speed;
    float turn_speed;
};

struct P_Player P_Player(struct Vec3 pos, float yaw, float hfov,
                         float move_speed, float turn_speed);

void P_handle_input(struct P_Player *self, float delta_time,
                    const struct R_BSP *bsp, struct M_MoverVec *movers);
struct Vec2 P_forward_vec(const struct P_Player *self);
struct Vec2 P_right_vec(const struct P_Player *self);
void P_interact(struct P_Player *self, const struct R_BSP *bsp,
                struct M_MoverVec *movers);
