#pragma once

#include "isize.h"
#include "p_guns.h"
#include "tx_tex.h"

#define TX_HUD_TEX_DIR "../resources/"
#define TX_N_HUD_FACES 3
#define TX_HUD_MAX_FACE_CD 5.f

struct Tx_HudTexs {

    struct Tx_Tex main;

    struct Tx_Tex faces[TX_N_HUD_FACES];
    isize_t cur_face;
    float update_face_cd;

    // first array for default frame, second for shooting frame
    struct Tx_Tex guns[2][P_N_GUN_TYPES];
    float gun_move_t; // used to make the gun sway while moving
};

struct Tx_HudTexs Tx_HudTexs(void);
void Tx_HudTexs_deinit(struct Tx_HudTexs *self);
void Tx_update_hud(struct Tx_HudTexs *self, float delta_time,
                   bool player_moved);
