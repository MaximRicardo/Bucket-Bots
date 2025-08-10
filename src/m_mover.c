#include "m_mover.h"
#include "isize.h"
#include "m_sector.h"
#include "math_funcs.h"
#include "p_player.h"
#include "vec3.h"
#include <stdio.h>

#define MOVE_DONE_EPSILON 0.01f

struct M_Mover M_Mover(struct M_Sector *sect)
{
    struct M_Mover ret;
    ret.sect = sect;
    return ret;
}

static float mover_dest_bottom(const struct M_Mover *self)
{
    if (self->sect->activated)
        return self->sect->b_bottom;
    else
        return self->sect->a_bottom;
}

static float mover_dest_top(const struct M_Mover *self)
{
    if (self->sect->activated)
        return self->sect->b_top;
    else
        return self->sect->a_top;
}

static bool mover_bottom_done(const struct M_Mover *self)
{
    return Math_approx_eq(self->sect->bottom, mover_dest_bottom(self),
                          MOVE_DONE_EPSILON);
}

static bool mover_top_done(const struct M_Mover *self)
{
    return Math_approx_eq(self->sect->top, mover_dest_top(self),
                          MOVE_DONE_EPSILON);
}

void M_run_mover(struct M_Mover *self, float delta_time,
                 const struct P_Player *player)
{
    float mov_dist = self->sect->move_speed * delta_time;

    bool player_inside =
        M_point_in_sector(self->sect, Vec3_to_Vec2(player->pos));
    // don't crush the player
    if (player_inside && P_top(player) > self->sect->top)
        self->sect->activated = !self->sect->activated;

    if (!mover_bottom_done(self)) {
        float dir = MATH_SIGN(mover_dest_bottom(self) - self->sect->bottom);
        self->sect->bottom += dir * mov_dist;
    }

    if (!mover_top_done(self)) {
        float dir = MATH_SIGN(mover_dest_top(self) - self->sect->top);
        self->sect->top += dir * mov_dist;
    }
}

bool M_mover_done(const struct M_Mover *self)
{
    return mover_top_done(self) && mover_bottom_done(self);
}

static bool sect_being_moved(struct M_MoverVec *movers,
                             const struct M_Sector *sect)
{
    for (isize_t i = 0; i < movers->size; ++i) {
        if (movers->elems[i].sect == sect)
            return true;
    }

    return false;
}

void M_add_mover(struct M_MoverVec *movers, const struct M_Mover *new)
{
    if (sect_being_moved(movers, new->sect))
        return;

    M_MoverVec_push_back(movers, *new);
}

// makes the sector snap to the correct height instead of being slightly off
static void finish_mover(struct M_Mover *self)
{
    self->sect->bottom = mover_dest_bottom(self);
    self->sect->top = mover_dest_top(self);
}

void M_run_movers(struct M_MoverVec *movers, float delta_time,
                  const struct P_Player *player)
{
    for (isize_t i = movers->size - 1; i >= 0; --i) {
        M_run_mover(&movers->elems[i], delta_time, player);
        if (M_mover_done(&movers->elems[i])) {
            finish_mover(&movers->elems[i]);
            M_MoverVec_erase(movers, i, NULL);
        }
    }
}

DEFINE_VECTORIMPL_FUNCS(M_MoverVec, struct M_Mover)
