#pragma once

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

void P_handle_input(struct P_Player *self, float delta_time);
struct Vec2 P_forward_vec(const struct P_Player *self);
struct Vec2 P_right_vec(const struct P_Player *self);
