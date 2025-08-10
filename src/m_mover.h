#pragma once

#include "m_sector.h"
#include "vector.h"

struct P_Player;

// moves a sector vertically
struct M_Mover {

    struct M_Sector *sect;
};

struct M_Mover M_Mover(struct M_Sector *sect);
void M_run_mover(struct M_Mover *self, float delta_time,
                 const struct P_Player *player);
bool M_mover_done(const struct M_Mover *self);

VECTORIMPL_CREATE_STRUCT(M_MoverVec, struct M_Mover);

// automatically handles duplicates
void M_add_mover(struct M_MoverVec *movers, const struct M_Mover *new);
void M_run_movers(struct M_MoverVec *movers, float delta_time,
                  const struct P_Player *player);

DECLARE_VECTORIMPL_FUNCS(M_MoverVec, struct M_Mover)
