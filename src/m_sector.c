#include "m_sector.h"
#include "m_wall.h"

struct M_Sector M_init_sector(float bottom, float top)
{
    struct M_Sector ret;
    ret.bottom = bottom;
    ret.top = top;
    ret.walls = M_WallVec_init();
    return ret;
}

void M_deinit_sector(struct M_Sector *self)
{
    M_WallVec_deinit(&self->walls);
}
