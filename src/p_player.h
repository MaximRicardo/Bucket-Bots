#pragma once

#include "vec3.h"

struct P_Player {

    struct Vec3 pos;
    float yaw;
};

void P_handle_input(struct P_Player *self);
