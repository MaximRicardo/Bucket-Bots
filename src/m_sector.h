#pragma once

#include "m_wall.h"

struct M_Sector {

    float bottom;
    float top;

    struct M_WallVec walls;
};

struct M_Sector M_Sector(float bottom, float top);
void M_Sector_deinit(struct M_Sector *self);
