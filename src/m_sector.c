#include "m_sector.h"
#include "m_wall.h"

struct M_Sector M_Sector(float bottom, float top)
{
    struct M_Sector ret;
    ret.bottom = bottom;
    ret.top = top;
    ret.walls = M_WallVec();
    return ret;
}

void M_Sector_deinit(struct M_Sector *self)
{
    M_WallVec_deinit(&self->walls, NULL);
}
