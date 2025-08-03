#pragma once

#include "m_wall.h"

struct M_Sector {

    float bottom;
    float top;

    struct M_WallVec walls;
};

struct M_Sector M_init_sector(float bottom, float top);
void M_deinit_sector(struct M_Sector *self);
