#pragma once

#include "vec3.h"

struct P_Player {

    struct Vec3 pos;
    float yaw;

    float hfov;
    float vfov;
};

struct P_Player P_Player(struct Vec3 pos, float yaw, float hfov);

void P_handle_input(struct P_Player *self, float delta_time);
struct Vec2 P_forward_vec(const struct P_Player *self);
struct Vec2 P_right_vec(const struct P_Player *self);
