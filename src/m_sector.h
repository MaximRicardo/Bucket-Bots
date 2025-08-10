#pragma once

#include "isize.h"
#include "m_wall.h"
#include "vec2.h"
#include "vector.h"

struct M_Sector {

    // the current top and bottom of the sector
    float bottom;
    float top;
    // the sector moves between these two heights whenever it is
    // activated or deactivated, respectively
    float a_bottom;
    float a_top;
    float b_bottom;
    float b_top;
    float move_speed;

    float brightness;

    // false by default
    bool activated;

    struct M_WallVec walls; // pre bsp splitting

    isize_t floor_tex;
    isize_t ceil_tex;

    bool visible;
};

struct M_Sector M_Sector(float a_bottom, float a_top, float b_bottom,
                         float b_top, float brightness, isize_t floor_tex,
                         isize_t ceil_tex);
void M_Sector_deinit(struct M_Sector *self);
void M_update_sector(struct M_Sector *self);
bool M_point_in_sector(const struct M_Sector *self, struct Vec2 p);

VECTORIMPL_CREATE_STRUCT(M_SectorVec, struct M_Sector);
DECLARE_VECTORIMPL_FUNCS(M_SectorVec, struct M_Sector)

void M_update_sectors(struct M_SectorVec *sects);
