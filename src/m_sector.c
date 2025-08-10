#include "m_sector.h"
#include "isize.h"
#include "m_wall.h"
#include "math_plane.h"
#include "vector.h"
#include <stdint.h>

struct M_Sector M_Sector(float a_bottom, float a_top, float b_bottom,
                         float b_top, float brightness, isize_t floor_tex,
                         isize_t ceil_tex)
{
    struct M_Sector ret;
    ret.top = a_top;
    ret.bottom = a_bottom;
    ret.a_bottom = a_bottom;
    ret.a_top = a_top;
    ret.b_bottom = b_bottom;
    ret.b_top = b_top;
    ret.brightness = brightness;
    ret.activated = false;
    ret.walls = M_WallVec();
    ret.floor_tex = floor_tex;
    ret.ceil_tex = ceil_tex;
    return ret;
}

void M_Sector_deinit(struct M_Sector *self)
{
    M_WallVec_deinit(&self->walls, NULL);
}

bool M_point_in_sector(const struct M_Sector *self, struct Vec2 p)
{
    for (int32_t i = 0; i < self->walls.size; ++i) {
        struct Math_Plane plane = Math_wall_plane(&self->walls.elems[i]);
        if (Math_point_behind(&plane, p))
            return false;
    }

    return true;
}

void M_update_sector(struct M_Sector *self)
{
    self->visible = false;
}

void M_update_sectors(struct M_SectorVec *sects)
{
    for (isize_t i = 0; i < sects->size; ++i)
        M_update_sector(&sects->elems[i]);
}

DEFINE_VECTORIMPL_FUNCS(M_SectorVec, struct M_Sector)
