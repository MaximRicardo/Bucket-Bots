#include "m_sector.h"
#include "isize.h"
#include "m_wall.h"
#include "vector.h"

struct M_Sector M_Sector(float bottom, float top, isize_t floor_tex,
                         isize_t ceil_tex)
{
    struct M_Sector ret;
    ret.bottom = bottom;
    ret.top = top;
    ret.walls = M_WallVec();
    ret.floor_tex = floor_tex;
    ret.ceil_tex = ceil_tex;
    return ret;
}

void M_Sector_deinit(struct M_Sector *self)
{
    M_WallVec_deinit(&self->walls, NULL);
}

DEFINE_VECTORIMPL_FUNCS(M_SectorVec, struct M_Sector)
