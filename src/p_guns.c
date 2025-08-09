#include "p_guns.h"
#include "err_funcs.h"
#include "math_funcs.h"
#include <stdint.h>

struct P_GunInfo P_GunInfo(float fire_cd, int32_t n_pellets, int32_t pellet_dmg,
                           float hor_spread)
{
    struct P_GunInfo ret;
    ret.fire_cd = fire_cd;
    ret.n_pellets = n_pellets;
    ret.pellet_dmg = pellet_dmg;
    ret.hor_spread = hor_spread;
    return ret;
}

struct P_GunInfo P_get_gun_info(enum P_GunType type)
{
    switch (type) {

    case P_PISTOL:
        return P_GunInfo(0.5f, 1, 10, 0.f);

    case P_SHOTGUN:
        return P_GunInfo(1.f, 5, 10, Math_deg_2_rad(20.f));

    case P_N_GUN_TYPES:
        Err_crash("P_N_GUN_TYPES is not a valid gun type\n");
    }
}
