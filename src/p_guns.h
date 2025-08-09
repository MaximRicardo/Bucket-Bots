#pragma once

#include <stdint.h>

enum P_GunType {

    P_PISTOL,
    P_SHOTGUN,
    P_N_GUN_TYPES,
};

struct P_GunInfo {

    float fire_cd;
    int32_t n_pellets;
    int32_t pellet_dmg;
    float hor_spread;
};

struct P_GunInfo P_GunInfo(float fire_cd, int32_t n_pellets, int32_t pellet_dmg,
                           float hor_spread);
struct P_GunInfo P_get_gun_info(enum P_GunType type);
