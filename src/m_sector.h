#pragma once

#include "isize.h"
#include "m_wall.h"
#include "vector.h"

struct M_Sector {

    float bottom;
    float top;

    struct M_WallVec walls;

    isize_t floor_tex;
    isize_t ceil_tex;
};

struct M_Sector M_Sector(float bottom, float top, isize_t floor_tex,
                         isize_t ceil_tex);
void M_Sector_deinit(struct M_Sector *self);

VECTORIMPL_CREATE_STRUCT(M_SectorVec, struct M_Sector);
DECLARE_VECTORIMPL_FUNCS(M_SectorVec, struct M_Sector)
